#include "widget.h"
#include "./ui_widget.h"

#include <QQuickWidget>
#include <QQmlContext>
#include <QVBoxLayout>

#include "breadcrumbbarwidget.h"
#include "foldernavigator.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);

    m_navigator = new FolderNavigator(this);

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    auto *breadcrumbs = new BreadcrumbBarWidget(m_navigator, this);
    breadcrumbs->setFixedHeight(40);
    layout->addWidget(breadcrumbs);

    m_folderView = new QQuickWidget(this);
    m_folderView->setResizeMode(QQuickWidget::SizeRootObjectToView);
    m_folderView->rootContext()->setContextProperty(QStringLiteral("navigator"), m_navigator);
    m_folderView->setSource(QUrl(QStringLiteral("qrc:/qml/qml/FolderView.qml")));
    layout->addWidget(m_folderView, 1);

    setLayout(layout);
}

Widget::~Widget()
{
    delete ui;
}
