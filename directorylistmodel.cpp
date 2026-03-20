#include "directorylistmodel.h"

#include <QDir>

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
  default:
    return {};
  }
}

QHash<int, QByteArray> DirectoryListModel::roleNames() const {
  return {
      {NameRole, "name"},
      {PathRole, "path"},
      {IsDirRole, "isDir"},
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

void DirectoryListModel::reload() {
  beginResetModel();
  m_entries.clear();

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
    m_entries.push_back(std::move(e));
  }

  endResetModel();
}

