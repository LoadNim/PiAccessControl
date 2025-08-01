#ifndef WIDGETENTRY_H
#define WIDGETENTRY_H

#include <QWidget>
#include "metatype.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class WidgetEntry;
}
QT_END_NAMESPACE

class WidgetEntry : public QWidget
{
    Q_OBJECT

public:
    WidgetEntry(QWidget* parent = nullptr);
    ~WidgetEntry();

signals:
    void request(WidgetRequest req);

private:
    Ui::WidgetEntry* ui;
};

#endif // WIDGETENTRY_H
