#include "directorylistmodel.h"

#include <QDir>
#include <QStandardPaths>
#include <QDateTime>

DirectoryListModel::DirectoryListModel(QObject *parent) : QAbstractListModel(parent) {}

int DirectoryListModel::rowCount(const QModelIndex &parent) const {
  if (parent.isValid()) {
    return 0;
  }
  return m_entries.size();
}

QVariant DirectoryListModel::data(const QModelIndex &index, int role) const {
  if (!index.isValid() || index.row() < 0 || index.row() >= m_entries.size()) {
    return {};
  }

  const auto &e = m_entries.at(index.row());
  switch (role) {
  case NameRole:
    return e.name;
  case PathRole:
    return e.path;
  case IsDirRole:
    return e.isDir;
  case LastModifiedRole:
    return e.lastModifiedMs;
  case SizeBytesRole:
    return e.sizeBytes;
  default:
    return {};
  }
}

QHash<int, QByteArray> DirectoryListModel::roleNames() const {
  return {
      {NameRole, "name"},
      {PathRole, "path"},
      {IsDirRole, "isDir"},
      {LastModifiedRole, "lastModified"},
      {SizeBytesRole, "sizeBytes"},
  };
}

QString DirectoryListModel::currentDir() const { return m_dirPath; }

void DirectoryListModel::setCurrentDir(const QString &dirPath) {
  const auto clean = QDir::cleanPath(dirPath);
  if (m_dirPath == clean) {
    return;
  }
  m_dirPath = clean;
  reload();
}

void DirectoryListModel::refresh() { reload(); }

void DirectoryListModel::reload() {
  beginResetModel();
  m_entries.clear();

  // Special virtual root for "此电脑".
  if (m_dirPath == QStringLiteral("__COMPUTER_ROOT__")) {
    auto addDir = [&](const QString &name, const QString &path) {
      if (name.isEmpty() || path.isEmpty()) {
        return;
      }
      Entry e;
      e.name = name;
      e.path = path;
      e.isDir = true;
      m_entries.push_back(std::move(e));
    };

    // Drives (C:/, D:/, E:/...)
    const auto drives = QDir::drives(); // QFileInfoList
    for (const QFileInfo &driveInfo : drives) {
      const QString driveRoot = driveInfo.absoluteFilePath();
      QDir d(driveRoot);
      if (!d.exists()) {
        continue;
      }

      QString display = driveRoot;
      if (display.endsWith('/') || display.endsWith('\\')) {
        display.chop(1);
      }
      // display is like "C:"
      if (display.size() >= 2 && display[1] == QLatin1Char(':')) {
        addDir(QStringLiteral("\u78c1\u76d8(%1)").arg(display), display + QDir::separator());
      }
    }

    // Place shortcuts
    addDir(QStringLiteral("\u684c\u9762"),
           QStandardPaths::writableLocation(QStandardPaths::DesktopLocation));
    addDir(QStringLiteral("\u6587\u6863"),
           QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation));

    endResetModel();
    return;
  }

  QDir dir(m_dirPath);
  dir.setFilter(QDir::NoDotAndDotDot | QDir::AllEntries | QDir::Hidden | QDir::System);
  dir.setSorting(QDir::DirsFirst | QDir::IgnoreCase | QDir::Name);

  const auto infos = dir.entryInfoList();
  m_entries.reserve(infos.size());
  for (const QFileInfo &fi : infos) {
    Entry e;
    e.name = fi.fileName();
    e.path = fi.absoluteFilePath();
    e.isDir = fi.isDir();
    e.lastModifiedMs = fi.lastModified().toMSecsSinceEpoch();
    e.sizeBytes = fi.size();
    m_entries.push_back(std::move(e));
  }

  endResetModel();
}

