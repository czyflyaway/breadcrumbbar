#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>

class FolderNavigator;
class QQuickWidget;

QT_BEGIN_NAMESPACE
namespace Ui {
class Widget;
}
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

private:
    Ui::Widget *ui;
    FolderNavigator *m_navigator = nullptr;
    QQuickWidget *m_sidebar = nullptr;
    QQuickWidget *m_folderView = nullptr;
};
#endif // WIDGET_H
