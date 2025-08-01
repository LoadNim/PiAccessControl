#ifndef WIDGETQR_H
#define WIDGETQR_H

#include <QWidget>
#include <QLineEdit>
#include "metatype.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class WidgetQR;
}
QT_END_NAMESPACE

class WidgetQR : public QWidget
{
    Q_OBJECT

public:
    WidgetQR(QWidget* parent = nullptr);
    ~WidgetQR();
    void getData(VisitorInfo& info) const;
    void clearUi();

protected:
    bool eventFilter(QObject* obj, QEvent* event) override;

signals:
    void request(WidgetRequest req);

private:
    Ui::WidgetQR *ui;
    QLineEdit* currentEdit = nullptr;
};

#endif // WIDGETQR_H
