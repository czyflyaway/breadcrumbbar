#include "breadcrumbbarwidget.h"

#include <QQmlContext>

#include "foldernavigator.h"

BreadcrumbBarWidget::BreadcrumbBarWidget(FolderNavigator *navigator, QWidget *parent)
    : QQuickWidget(parent) {
  setResizeMode(QQuickWidget::SizeRootObjectToView);
  setClearColor(Qt::transparent);

  rootContext()->setContextProperty(QStringLiteral("navigator"), navigator);
  setSource(QUrl(QStringLiteral("qrc:/qml/qml/BreadcrumbBar.qml")));
}

