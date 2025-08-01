#include "keypad.h"
#include "ui_keypad.h"

KeyPad::KeyPad(QWidget* parent)
    : QWidget(parent)
    , ui(new Ui::KeyPad)
{
    ui->setupUi(this);

    const QList<QPushButton*> numBtns =
    {
        ui->btnNum0, ui->btnNum1, ui->btnNum2, ui->btnNum3, ui->btnNum4,
        ui->btnNum5, ui->btnNum6, ui->btnNum7, ui->btnNum8, ui->btnNum9
    };

    // 숫자 버튼 시그널 연결
    for (QPushButton* numBtn : numBtns)
    {
        connect(numBtn, &QPushButton::clicked, this, [=]{
            emit numClicked(numBtn->text());
        });
    }

    // 백 스페이스 시그널 연결
    connect(ui->btnBackSp, &QPushButton::clicked, this, [=]{
        emit backspClicked();
    });
}

KeyPad::~KeyPad()
{
    delete ui;
}
