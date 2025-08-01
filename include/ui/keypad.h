#ifndef KEYPAD_H
#define KEYPAD_H

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui {
class KeyPad;
}
QT_END_NAMESPACE

class KeyPad : public QWidget
{
    Q_OBJECT

public:
    KeyPad(QWidget* parent = nullptr);
    ~KeyPad();

signals:
    void numClicked(const QString& num);
    void backspClicked();

private:
    Ui::KeyPad *ui;
};

#endif // KEYPAD_H
