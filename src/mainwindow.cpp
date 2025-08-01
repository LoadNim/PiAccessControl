#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // 카메라 관련 포인터 초기화
    m_pCamera = new Camera;
    m_pCamThread = new QThread(this);
    m_pCamera->moveToThread(m_pCamThread);
    m_pCamThread->start();

    // 위젯 포인터 초기화
    m_pWidgetMain = new WidgetMain(this);
    m_pWidgetEntry = new WidgetEntry(this);
    m_pWidgetRegist = new WidgetRegist(this);
    m_pWidgetQR = new WidgetQR(this);
    m_pWidgetVideo = new WidgetVideo(this);

    // Widget ID 매핑
    m_pWidgets[static_cast<int>(WidgetId::Main)] = m_pWidgetMain;
    m_pWidgets[static_cast<int>(WidgetId::Entry)] = m_pWidgetEntry;
    m_pWidgets[static_cast<int>(WidgetId::Regist)] = m_pWidgetRegist;
    m_pWidgets[static_cast<int>(WidgetId::QR)] = m_pWidgetQR;
    m_pWidgets[static_cast<int>(WidgetId::VideoFace)] = m_pWidgetVideo;
    m_pWidgets[static_cast<int>(WidgetId::VideoQR)] = m_pWidgetVideo;
    m_pWidgets[static_cast<int>(WidgetId::VideoRegist)] = m_pWidgetVideo;

    // StackedWidget 등록
    for (QWidget* p : m_pWidgets)
    {
        ui->stackedWidget->addWidget(p);
    }

    // Signal - Slot 연결
    for (int i = 0; i < 4; ++i)
    {
        connect(m_pWidgets[i], SIGNAL(request(WidgetRequest)),
                this, SLOT(changeWidget(WidgetRequest)));
    }

    connect(this, &MainWindow::setCamMode, m_pCamera,
            &Camera::setMode, Qt::QueuedConnection);

    connect(m_pCamera, &Camera::displayFrame, this, [this](QImage img){
        m_pWidgetVideo->displayFrame(img);
    });

    connect(m_pCamera, &Camera::sendEntryFace, this, [this](cv::Mat img){
        changeWidget({WidgetId::Main});
        qDebug() << "단일 이미지 검출 성공";
        // 추후 이미지 네트워크 모듈에 전송 + 안내 팝업 출력
    });

    connect(m_pCamera, &Camera::sendRegistFace, this, [this](std::vector<cv::Mat> imgs){
        changeWidget({WidgetId::Main});
        qDebug() << "이미지 90장 수집 성공";
        // 추후 이미지 네트워크 모듈에 전송 + 안내 팝업 출력
    });

    connect(m_pCamera, &Camera::sendDecodedQR, this, [this](std::string){
        changeWidget({WidgetId::Main});
        qDebug() << "QR 검출 성공";
        // 추후 QR 디코드 값 네트워크 모듈에 전송 + 안내 팝업 출력
    });

    connect(m_pCamera, &Camera::timeOut, this, [this]{
        changeWidget({WidgetId::Main});
        qDebug() << "시간 초과";
        // 추후 네트워크 모듈에 있는 잔여 정보 삭제 + 안내 팝업 출력
    });
}

void MainWindow::changeWidget(const WidgetRequest& req)
{
    // 위젯 변경
    ui->stackedWidget->setCurrentWidget
        (m_pWidgets[static_cast<int>(req.id)]);

    // 카메라 처리
    bool isVideo = static_cast<int>(req.id) >= static_cast<int>(WidgetId::VideoFace);
    if(isVideo)
    {
        switch(static_cast<int>(req.id))
        {
        case static_cast<int>(WidgetId::VideoFace):
            emit setCamMode(Camera::Mode::EntryFace);
            break;
        case static_cast<int>(WidgetId::VideoQR):
            emit setCamMode(Camera::Mode::QR);
            break;
        case static_cast<int>(WidgetId::VideoRegist):
            emit setCamMode(Camera::Mode::Regist);
            break;
        default:
            break;
        }
    }

    // 데이터가 있으면 네트워크행
    if (!std::holds_alternative<std::monostate>(req.data))
    {
        // 추후 작성
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}
