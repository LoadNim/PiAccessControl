#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <opencv2/opencv.hpp>
#include <QThread>
#include <QDebug>

#include "metatype.h"
#include "widgetmain.h"
#include "widgetentry.h"
#include "widgetregist.h"
#include "widgetqr.h"
#include "widgetvideo.h"
#include "camera.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

signals:
    void setCamMode(Camera::Mode);

private slots:
    void changeWidget(const WidgetRequest& req);

private:
    Ui::MainWindow *ui;

    // 서브 위젯 포인터
    WidgetMain* m_pWidgetMain {};
    WidgetEntry* m_pWidgetEntry {};
    WidgetRegist* m_pWidgetRegist {};
    WidgetQR* m_pWidgetQR {};
    WidgetVideo* m_pWidgetVideo {};

    // Widget ID 매핑용
    QWidget* m_pWidgets[7] {};

    // 카메라 관련 포인터
    Camera* m_pCamera {};
    QThread* m_pCamThread {};
};
#endif // MAINWINDOW_H
