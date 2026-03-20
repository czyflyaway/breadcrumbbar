#pragma once

#include <QObject>
#include <QStringList>

#include "directorylistmodel.h"

class FolderNavigator final : public QObject {
  Q_OBJECT
  Q_PROPERTY(QString currentPath READ currentPath WRITE setCurrentPath NOTIFY currentPathChanged)
  Q_PROPERTY(QStringList crumbs READ crumbs NOTIFY crumbsChanged)
  Q_PROPERTY(bool canGoBack READ canGoBack NOTIFY canGoBackChanged)
  Q_PROPERTY(QStringList places READ places CONSTANT)
  Q_PROPERTY(bool placesExpanded READ placesExpanded NOTIFY placesExpandedChanged)
  Q_PROPERTY(QString activePlace READ activePlace NOTIFY activePlaceChanged)
  Q_PROPERTY(DirectoryListModel *dirModel READ dirModel CONSTANT)

public:
  explicit FolderNavigator(QObject *parent = nullptr);

  QString currentPath() const;
  void setCurrentPath(const QString &path);

  QStringList crumbs() const;
  bool canGoBack() const;
  QStringList places() const;
  bool placesExpanded() const;
  QString activePlace() const;
  DirectoryListModel *dirModel();

  Q_INVOKABLE void goUp();
  Q_INVOKABLE void activateCrumb(int index);
  Q_INVOKABLE void openPath(const QString &path);
  Q_INVOKABLE void refresh();
  Q_INVOKABLE void togglePlacesExpanded();
  Q_INVOKABLE void openPlace(int index);

signals:
  void currentPathChanged();
  void crumbsChanged();
  void canGoBackChanged();
  void placesExpandedChanged();
  void activePlaceChanged();

private:
  void rebuildCrumbs();
  QString normalizeExistingDir(const QString &path) const;
  QString placePathByName(const QString &name) const;
  QString driveDisplayName(const QString &rootPath) const;
  bool isAtPlaceRoot() const;

  QString m_currentPath;
  QStringList m_crumbs;
  QStringList m_places;
  bool m_placesExpanded = true;
  QString m_activePlace;
  QString m_activePlacePath;
  DirectoryListModel m_dirModel;
};

