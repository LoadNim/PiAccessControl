#ifndef WIDGETMAIN_H
#define WIDGETMAIN_H

#include <QWidget>
#include "metatype.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class WidgetMain;
}
QT_END_NAMESPACE

class WidgetMain : public QWidget
{
    Q_OBJECT

public:
    WidgetMain(QWidget* parent = nullptr);
    ~WidgetMain();

signals:
    void request(WidgetRequest req);

private:
    Ui::WidgetMain *ui;
};

#endif // WIDGETMAIN_H
