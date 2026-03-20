#pragma once

#include <QAbstractListModel>
#include <QFileInfo>
#include <QVector>

class DirectoryListModel final : public QAbstractListModel {
  Q_OBJECT

public:
  enum Roles : int {
    NameRole = Qt::UserRole + 1,
    PathRole,
    IsDirRole,
    LastModifiedRole,
    SizeBytesRole,
  };
  Q_ENUM(Roles)

  explicit DirectoryListModel(QObject *parent = nullptr);

  int rowCount(const QModelIndex &parent = QModelIndex()) const override;
  QVariant data(const QModelIndex &index, int role) const override;
  QHash<int, QByteArray> roleNames() const override;

  QString currentDir() const;
  void setCurrentDir(const QString &dirPath);
  void refresh();

private:
  struct Entry {
    QString name;
    QString path;
    bool isDir = false;
    qint64 lastModifiedMs = 0; // epoch milliseconds
    qint64 sizeBytes = 0;
  };

  void reload();

  QString m_dirPath;
  QVector<Entry> m_entries;
};

