#include "foldernavigator.h"

#include <QDir>
#include <QFileInfo>
#include <QRegularExpression>
#include <QStandardPaths>
#include <QDebug>
namespace {
QString firstValidPath(const QStringList &candidates) {
  for (const QString &path : candidates) {
    QFileInfo fi(path);
    if (fi.exists() && fi.isDir()) {
      return fi.absoluteFilePath();
    }
  }
  return {};
}
} // namespace

static const QString kComputerRootMarker = QStringLiteral("__COMPUTER_ROOT__");

FolderNavigator::FolderNavigator(QObject *parent) : QObject(parent), m_dirModel(this) {
  m_places.clear();
  m_places << QString::fromUtf8(u8"桌面")
      << QString::fromUtf8(u8"文档")
      << QString::fromUtf8(u8"下载")
      << QString::fromUtf8(u8"微信文件");
  openPlace(1);
}

QString FolderNavigator::normalizeExistingDir(const QString &path) const {
  if (path == kComputerRootMarker) {
    return kComputerRootMarker;
  }
  QFileInfo fi(QDir::cleanPath(path));
  if (!fi.exists()) {
    return {};
  }
  if (fi.isFile()) {
    fi = QFileInfo(fi.absolutePath());
  }
  if (!fi.isDir()) {
    return {};
  }
  return fi.absoluteFilePath();
}

QString FolderNavigator::currentPath() const { return m_currentPath; }

void FolderNavigator::setCurrentPath(const QString &path) {
  const QString normalized = normalizeExistingDir(path);
  if (normalized.isEmpty()) {
    return;
  }

  const bool wasAtPlaceRoot = isAtPlaceRoot();
  const bool nextAtPlaceRoot = (normalized == m_activePlacePath);
  const bool changedPath = (m_currentPath != normalized);

  m_currentPath = normalized;
  m_dirModel.setCurrentDir(m_currentPath);
  rebuildCrumbs();

  if (changedPath) {
    emit currentPathChanged();
  }
  if (wasAtPlaceRoot != nextAtPlaceRoot) {
    emit canGoBackChanged();
  }
}

QStringList FolderNavigator::crumbs() const { return m_crumbs; }

bool FolderNavigator::canGoBack() const { return !isAtPlaceRoot(); }

QStringList FolderNavigator::places() const { return m_places; }

bool FolderNavigator::placesExpanded() const { return m_placesExpanded; }

QString FolderNavigator::activePlace() const { return m_activePlace; }

DirectoryListModel *FolderNavigator::dirModel() { return &m_dirModel; }

bool FolderNavigator::isAtPlaceRoot() const { return !m_activePlacePath.isEmpty() && m_currentPath == m_activePlacePath; }

void FolderNavigator::goUp() {
  if (!canGoBack()) {
    return;
  }

  // 根据面包屑重建父级路径，避免直接依赖当前路径成员变量。
  // crumbs:
  //  - ["本地", <place>]                         => Place 根目录（canGoBack=false 已拦截）
  //  - ["本地", "此电脑"]                        => 回到当前 Place 根目录
  //  - ["本地", "此电脑", "磁盘(C:)"]              => 回到“此电脑”
  //  - ["本地", "此电脑", "磁盘(C:)", seg1, seg2]  => 去掉最后一段 seg2
  if (m_crumbs.size() == 2 && m_crumbs.value(1) == QString::fromUtf8("此电脑")) {
    setCurrentPath(m_activePlacePath);
    return;
  }

  if (m_crumbs.size() == 3) {
    // drive root -> computer root
    setCurrentPath(kComputerRootMarker);
    return;
  }

  if (m_crumbs.size() >= 4) {
    // parse "磁盘(C:)" -> "C:"
    const QString diskCrumb = m_crumbs.value(2);
    const int l = diskCrumb.indexOf('(');
    const int r = diskCrumb.indexOf(')', l + 1);
    if (l >= 0 && r > l + 1) {
      const QString driveToken = diskCrumb.mid(l + 1, r - (l + 1)); // like "C:"
      QString target = driveToken + QDir::separator();
      // parent segments: crumbs[3..size-2]
      for (int i = 3; i < m_crumbs.size() - 1; ++i) {
        target = QDir(target).filePath(m_crumbs.value(i));
      }
      setCurrentPath(target);
    }
  }
}

void FolderNavigator::activateCrumb(int index) {
  if (index < 0 || index >= m_crumbs.size()) {
    return;
  }
  qDebug() << "index:" << index;
  if (isAtPlaceRoot()) {
      qDebug() << "index:" << index;
    // "本地 > 文档" 场景点击任意节点 => 回到当前 Place 根目录并刷新列表
    setCurrentPath(m_activePlacePath);
    m_dirModel.refresh();
    return;
  }

  // 非 Place 根目录：根据 crumbs 的节点决定跳转目标
  // 文件系统模式: 本地 > 此电脑 > 磁盘(C:) > Users > ...
  if (index == 0) {
    // 回到当前 Place 根目录（桌面/文档/下载/微信文件）
    setCurrentPath(m_activePlacePath);
    m_dirModel.refresh();
    return;
  }
  if (index == 1) {
    // 进入 "此电脑" 根视图（驱动器分区 + 桌面/文档）
    setCurrentPath(kComputerRootMarker);
    m_dirModel.refresh();
    return;
  }

  QString current = QDir::cleanPath(m_currentPath);
  if (!(current.size() >= 2 && current[1] == QLatin1Char(':'))) {
    return;
  }

  const QString driveRoot = current.left(2) + QDir::separator();
  if (index == 2) {
    setCurrentPath(driveRoot);
    return;
  }

  QString target = driveRoot;
  const QStringList extra = m_crumbs.mid(3, index - 2);
  for (const QString &segment : extra) {
    target = QDir(target).filePath(segment);
  }
  setCurrentPath(target);
}

void FolderNavigator::openPath(const QString &path) { setCurrentPath(path); }

void FolderNavigator::refresh() { m_dirModel.refresh(); }

void FolderNavigator::togglePlacesExpanded() {
  m_placesExpanded = !m_placesExpanded;
  emit placesExpandedChanged();
}

QString FolderNavigator::placePathByName(const QString &name) const {
  if (name == QString::fromUtf8(u8"桌面")) {
    return firstValidPath({QStandardPaths::writableLocation(QStandardPaths::DesktopLocation), QDir::homePath()});
  }
  if (name == QString::fromUtf8(u8"文档")) {
    return firstValidPath({QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation), QDir::homePath()});
  }
  if (name == QString::fromUtf8(u8"下载")) {
    return firstValidPath({QStandardPaths::writableLocation(QStandardPaths::DownloadLocation), QDir::homePath()});
  }
  if (name == QString::fromUtf8(u8"微信文件")) {
    const QString docs = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
    return firstValidPath({QDir(docs).filePath(QStringLiteral("WeChat Files")), docs, QDir::homePath()});
  }
  return {};
}

void FolderNavigator::openPlace(int index) {
  if (index < 0 || index >= m_places.size()) {
    return;
  }

  const QString placeName = m_places.at(index);
  const QString placePath = placePathByName(placeName);
  if (placePath.isEmpty()) {
    return;
  }

  const bool canBackBefore = canGoBack();
  const bool placeChanged = (m_activePlace != placeName);
  m_activePlace = placeName;
  m_activePlacePath = placePath;
  if (placeChanged) {
    emit activePlaceChanged();
  }

  setCurrentPath(m_activePlacePath);

  if (canBackBefore != canGoBack()) {
    emit canGoBackChanged();
  }
}

QString FolderNavigator::driveDisplayName(const QString &rootPath) const {
  QString drive = rootPath;
  if (drive.endsWith('/') || drive.endsWith('\\')) {
    drive.chop(1);
  }
  return QStringLiteral("\u78c1\u76d8(%1)").arg(drive);
}

void FolderNavigator::rebuildCrumbs() {
  QStringList next;

  if (m_currentPath == kComputerRootMarker) {
    next << QString::fromUtf8(u8"本地") << QString::fromUtf8(u8"此电脑");
  } else if (isAtPlaceRoot()) {
    next << QString::fromUtf8(u8"本地") << m_activePlace;
  } else {
    next << QString::fromUtf8(u8"本地") << QString::fromUtf8(u8"此电脑");
  
    const QString clean = QDir::cleanPath(m_currentPath);
    if (clean.size() >= 2 && clean[1] == QLatin1Char(':')) {
      const QString driveRoot = clean.left(2) + QDir::separator();
      next << driveDisplayName(driveRoot);

      QString rest = clean.mid(2);
      if (rest.startsWith('/') || rest.startsWith('\\')) {
        rest = rest.mid(1);
      }
      const auto parts = rest.split(QRegularExpression(R"([/\\]+)"), Qt::SkipEmptyParts);
      next.append(parts);
    } else {
      const auto parts = clean.split(QRegularExpression(R"([/\\]+)"), Qt::SkipEmptyParts);
      next.append(parts);
    }
  }

  if (next != m_crumbs) {
    m_crumbs = next;
    emit crumbsChanged();
  }
}

