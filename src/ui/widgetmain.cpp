#include "widgetmain.h"
#include "ui_widgetmain.h"

WidgetMain::WidgetMain(QWidget* parent)
    : QWidget(parent)
    , ui(new Ui::WidgetMain)
{
    ui->setupUi(this);

    // 버튼 클릭 시그널 호출
    connect(ui->btnEntry, &QPushButton::clicked, this, [=]{
        emit request({WidgetId::Entry});
    });

    connect(ui->btnRegist, &QPushButton::clicked, this, [=]{
        emit request({WidgetId::Regist});
    });
}

WidgetMain::~WidgetMain()
{
    delete ui;
}
