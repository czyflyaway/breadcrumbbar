#include "foldernavigator.h"

#include <QDir>
#include <QFileInfo>
#include <QRegularExpression>
#include <QStandardPaths>

static QString defaultStartPath() {
  const auto docs = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
  if (!docs.isEmpty()) {
    return docs;
  }
  return QDir::homePath();
}

FolderNavigator::FolderNavigator(QObject *parent)
    : QObject(parent), m_dirModel(this) {
  setCurrentPath(defaultStartPath());
}

QString FolderNavigator::currentPath() const { return m_currentPath; }

void FolderNavigator::setCurrentPath(const QString &path) {
  const auto clean = QDir::cleanPath(path);
  if (m_currentPath == clean) {
    return;
  }

  QFileInfo fi(clean);
  if (!fi.exists()) {
    return;
  }
  if (fi.isFile()) {
    fi = QFileInfo(fi.absolutePath());
  }
  if (!fi.isDir()) {
    return;
  }

  m_currentPath = fi.absoluteFilePath();
  m_dirModel.setCurrentDir(m_currentPath);
  rebuildCrumbs();

  emit currentPathChanged();
}

QStringList FolderNavigator::crumbs() const { return m_crumbs; }

DirectoryListModel *FolderNavigator::dirModel() { return &m_dirModel; }

void FolderNavigator::goUp() {
  QDir dir(m_currentPath);
  if (dir.cdUp()) {
    setCurrentPath(dir.absolutePath());
  }
}

void FolderNavigator::activateCrumb(int index) {
  if (index < 0 || index >= m_crumbs.size()) {
    return;
  }

  // Rebuild absolute path by joining from root/drive
  QStringList parts = m_crumbs.mid(0, index + 1);

  // Windows drive like "C:" is kept as first crumb.
  QString target;
  if (!parts.isEmpty() && parts.first().endsWith(':')) {
    target = parts.takeFirst() + QDir::separator();
  } else if (QDir::isAbsolutePath(m_currentPath)) {
    target = QDir::rootPath();
  }

  for (const auto &p : parts) {
    if (target.isEmpty()) {
      target = p;
    } else {
      target = QDir(target).filePath(p);
    }
  }
  if (!target.isEmpty()) {
    setCurrentPath(target);
  }
}

void FolderNavigator::openPath(const QString &path) { setCurrentPath(path); }

void FolderNavigator::rebuildCrumbs() {
  QStringList next;

  const QString clean = QDir::cleanPath(m_currentPath);
  if (clean.isEmpty()) {
    next = QStringList();
  } else if (clean.size() >= 2 && clean[1] == QLatin1Char(':')) {
    // Windows: "C:/a/b"
    const QString drive = clean.left(2);
    next.push_back(drive);
    QString rest = clean.mid(2);
    if (rest.startsWith('/') || rest.startsWith('\\')) {
      rest = rest.mid(1);
    }
    const auto parts = rest.split(QRegularExpression(R"([/\\]+)"), Qt::SkipEmptyParts);
    next.append(parts);
  } else {
    // Unix-like: "/a/b"
    const auto parts = clean.split(QRegularExpression(R"(/+)"), Qt::SkipEmptyParts);
    if (clean.startsWith('/')) {
      next.push_back(QStringLiteral("/"));
    }
    next.append(parts);
  }

  if (next != m_crumbs) {
    m_crumbs = next;
    emit crumbsChanged();
  }
}

