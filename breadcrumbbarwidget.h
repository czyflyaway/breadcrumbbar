#pragma once

#include <QQuickWidget>

class FolderNavigator;

class BreadcrumbBarWidget final : public QQuickWidget {
  Q_OBJECT

public:
  explicit BreadcrumbBarWidget(FolderNavigator *navigator, QWidget *parent = nullptr);
};

