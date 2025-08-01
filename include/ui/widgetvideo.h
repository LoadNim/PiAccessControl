#ifndef WIDGETVIDEO_H
#define WIDGETVIDEO_H

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui {
class WidgetVideo;
}
QT_END_NAMESPACE

class WidgetVideo : public QWidget
{
    Q_OBJECT

public:
    WidgetVideo(QWidget* parent = nullptr);
    ~WidgetVideo();
    void displayFrame(QImage frameImg);

private:
    Ui::WidgetVideo* ui;
};

#endif // WIDGETVIDEO_H
