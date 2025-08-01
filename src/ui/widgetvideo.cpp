#include "widgetvideo.h"
#include "ui_widgetvideo.h"
#include <QDebug>

WidgetVideo::WidgetVideo(QWidget* parent)
    : QWidget(parent)
    , ui(new Ui::WidgetVideo)
{
    ui->setupUi(this);
}

void WidgetVideo::displayFrame(QImage frameImg)
{
    QPixmap pixMap = QPixmap::fromImage(frameImg);
    ui->labelVideo->setPixmap((
        pixMap.scaled(size(),
        Qt::IgnoreAspectRatio,
        Qt::SmoothTransformation)));
}

WidgetVideo::~WidgetVideo()
{
    delete ui;
}
