#include "widgetentry.h"
#include "ui_widgetentry.h"

WidgetEntry::WidgetEntry(QWidget* parent)
    : QWidget(parent)
    , ui(new Ui::WidgetEntry)
{
    ui->setupUi(this);

    // 버튼 클릭 시그널 호출
    connect(ui->btnFace, &QPushButton::clicked, this, [=]{
        emit request({WidgetId::VideoFace});
    });

    connect(ui->btnQR, &QPushButton::clicked, this, [=]{
        emit request({WidgetId::QR});
    });

    connect(ui->btnPrev, &QPushButton::clicked, this, [=]{
        emit request({WidgetId::Main});
    });
}

WidgetEntry::~WidgetEntry()
{
    delete ui;
}
