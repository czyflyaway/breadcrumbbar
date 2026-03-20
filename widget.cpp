#include "widget.h"
#include "./ui_widget.h"

#include <QQuickWidget>
#include <QQuickItem>
#include <QQmlContext>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QDebug>

#include "breadcrumbbarwidget.h"
#include "foldernavigator.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);

    m_navigator = new FolderNavigator(this);

    auto *mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    m_sidebar = new QQuickWidget(this);
    m_sidebar->setResizeMode(QQuickWidget::SizeRootObjectToView);
    m_sidebar->rootContext()->setContextProperty(QStringLiteral("navigator"), m_navigator);
    m_sidebar->setSource(QUrl(QStringLiteral("qrc:/qml/qml/Sidebar.qml")));
    mainLayout->addWidget(m_sidebar);

    auto *rightPane = new QWidget(this);
    auto *rightLayout = new QVBoxLayout(rightPane);
    rightLayout->setContentsMargins(0, 0, 0, 0);
    rightLayout->setSpacing(0);

    auto *breadcrumbs = new BreadcrumbBarWidget(m_navigator, rightPane);
    breadcrumbs->setFixedHeight(40);
    rightLayout->addWidget(breadcrumbs);

    m_folderView = new QQuickWidget(rightPane);
    m_folderView->setResizeMode(QQuickWidget::SizeRootObjectToView);
    m_folderView->rootContext()->setContextProperty(QStringLiteral("navigator"), m_navigator);
    m_folderView->setSource(QUrl(QStringLiteral("qrc:/qml/qml/FolderView.qml")));

    // Wire QML signals -> C++ handlers.
    // QML root object may not exist immediately after setSource().
    connect(m_folderView, &QQuickWidget::statusChanged, this, [this](QQuickWidget::Status status) {
        if (status != QQuickWidget::Ready) {
            return;
        }
        QQuickItem *root = m_folderView ? m_folderView->rootObject() : nullptr;
        if (!root) {
            return;
        }

        QObject::connect(root, SIGNAL(openRequested(QString, QString, QString)), this,
                         SLOT(onOpenRequested(QString, QString, QString)), Qt::UniqueConnection);
        QObject::connect(root, SIGNAL(shareRequested(QString, QString, QString)), this,
                         SLOT(onShareRequested(QString, QString, QString)), Qt::UniqueConnection);
    });

    rightLayout->addWidget(m_folderView, 1);

    mainLayout->addWidget(rightPane, 1);

    setLayout(mainLayout);
}

Widget::~Widget()
{
    delete ui;
}

void Widget::onOpenRequested(const QString &path, const QString &name, const QString &type) {
    qDebug() << "[FolderView] openRequested" << "path=" << path << "name=" << name << "type=" << type;
}

void Widget::onShareRequested(const QString &path, const QString &name, const QString &type) {
    qDebug() << "[FolderView] shareRequested" << "path=" << path << "name=" << name << "type=" << type;
}
