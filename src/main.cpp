#include "mainwindow.h"
#include "metatype.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    qRegisterMetaType<cv::Mat>("cv::Mat");
    qRegisterMetaType<MatVec>("MatVec");

    MainWindow w;
    w.show();
    return a.exec();
}
