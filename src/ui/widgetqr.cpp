#include "widgetqr.h"
#include "ui_widgetqr.h"

WidgetQR::WidgetQR(QWidget* parent)
    : QWidget(parent)
    , ui(new Ui::WidgetQR)
{
    ui->setupUi(this);

    // 이전 다음 버튼 signal 연결
    connect(ui->btnPrev, &QPushButton::clicked, this, [=]{
        emit request({WidgetId::Entry});
        clearUi();
    });

    connect(ui->btnSubmit, &QPushButton::clicked, this, [=]{
        VisitorInfo info;
        getData(info);
        emit request({WidgetId::VideoQR, info});
        clearUi();
    });

    // 모든 LineEdit에 eventFilter 설치
    ui->lineDong->installEventFilter(this);
    ui->lineHo->installEventFilter(this);
    ui->linePh->installEventFilter(this);

    // KeyPad와 연동
    connect(ui->keypad, &KeyPad::numClicked, this, [=](const QString& num){
        if (currentEdit)
        {
            currentEdit->insert(num);
        }
    });

    connect(ui->keypad, &KeyPad::backspClicked, this, [=]{
        if (currentEdit)
        {
            QString text = currentEdit->text();
            text.chop(1);
            currentEdit->setText(text);
        }
    });
}

bool WidgetQR::eventFilter(QObject* obj, QEvent* event)
{
    // QLineEdit에 FocusIn 이벤트가 발생하면 currentEdit 갱신 + 시각화
    if ((obj == ui->lineDong || obj == ui->lineHo || obj == ui->linePh) &&
        event->type() == QEvent::FocusIn)
    {
        // 이전 currentEdit 테두리 복구
        static QLineEdit* prevEdit = nullptr;
        if (prevEdit && prevEdit != obj)
            prevEdit->setStyleSheet("");

        currentEdit = static_cast<QLineEdit*>(obj);
        currentEdit->setStyleSheet("border: 2px solid blue;");
        prevEdit = currentEdit;
    }
    return QWidget::eventFilter(obj, event);
}

void WidgetQR::getData(VisitorInfo& info) const
{
    info.dong = ui->lineDong->text();
    info.ho = ui->lineHo->text();
    info.phone = ui->linePh->text();
    info.purpose = ui->cbboxPurpose->currentText();
}

void WidgetQR::clearUi()
{
    ui->lineDong->clear();
    ui->lineHo->clear();
    ui->linePh->clear();
    ui->cbboxPurpose->setCurrentIndex(0);

    if (currentEdit)
        currentEdit->setStyleSheet("");
    currentEdit = nullptr;
}

WidgetQR::~WidgetQR()
{
    delete ui;
}
