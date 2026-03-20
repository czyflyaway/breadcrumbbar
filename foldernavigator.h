#pragma once

#include <QObject>
#include <QStringList>

#include "directorylistmodel.h"

class FolderNavigator final : public QObject {
  Q_OBJECT
  Q_PROPERTY(QString currentPath READ currentPath WRITE setCurrentPath NOTIFY currentPathChanged)
  Q_PROPERTY(QStringList crumbs READ crumbs NOTIFY crumbsChanged)
  Q_PROPERTY(DirectoryListModel *dirModel READ dirModel CONSTANT)

public:
  explicit FolderNavigator(QObject *parent = nullptr);

  QString currentPath() const;
  void setCurrentPath(const QString &path);

  QStringList crumbs() const;
  DirectoryListModel *dirModel();

  Q_INVOKABLE void goUp();
  Q_INVOKABLE void activateCrumb(int index);
  Q_INVOKABLE void openPath(const QString &path);

signals:
  void currentPathChanged();
  void crumbsChanged();

private:
  void rebuildCrumbs();

  QString m_currentPath;
  QStringList m_crumbs;
  DirectoryListModel m_dirModel;
};

