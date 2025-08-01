#ifndef WIDGETREGIST_H
#define WIDGETREGIST_H

#include <QWidget>
#include <QLineEdit>
#include "metatype.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class WidgetRegist;
}
QT_END_NAMESPACE

class WidgetRegist : public QWidget
{
    Q_OBJECT

public:
    WidgetRegist(QWidget* parent = nullptr);
    ~WidgetRegist();
    void getData(RegisterInfo& info) const;
    void clearUi();

protected:
    bool eventFilter(QObject* obj, QEvent* event) override;

signals:
    void request(WidgetRequest req);

private:
    Ui::WidgetRegist *ui;
    QLineEdit* currentEdit = nullptr;
};

#endif // WIDGETREGIST_H
