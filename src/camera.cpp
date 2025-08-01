#include "camera.h"

Camera::Camera(QObject* parent) : QObject(parent), m_frameTimer(new QTimer(this))
{
    m_cam.open(1);
    m_cam.set(cv::CAP_PROP_FRAME_WIDTH, 1280);
    m_cam.set(cv::CAP_PROP_FRAME_HEIGHT, 720);

    if(!m_faceModel.load("C:/opencv/build/etc/haarcascades/haarcascade_frontalface_default.xml"))
    {
        qDebug() << "Haarcascade 경로 오류";
        return;
    }

    m_frameTimer->setInterval(33);
    connect(m_frameTimer, &QTimer::timeout, this, &Camera::cameraLoop);
}

void Camera::setMode(Mode m)
{
    if(m_frameTimer->thread() != thread())
    {
        m_frameTimer->moveToThread(thread());
    }

    m_mode = m;
    m_faceRegist.clear();
    m_cameraTimer.restart();

    if (m_mode == Mode::None)
    {
        m_frameTimer->stop();
    }
    else
    {
        m_frameTimer->start();
    }
}

void Camera::cameraLoop()
{
    if (m_cameraTimer.elapsed() > 30'000)
    {
        emit timeOut();
        setMode(Mode::None);
        return;
    }

    m_cam >> m_originImg;
    m_rgbImg = m_originImg.clone();

    switch(m_mode)
    {
    case Mode::EntryFace:
        entryFaceMode();
        break;
    case Mode::QR:
        qrMode();
        break;
    case Mode::Regist:
        registMode();
        break;
    default:
        break;
    }

    cv::cvtColor(m_rgbImg, m_rgbImg, cv::COLOR_BGR2RGB);

    emit displayFrame(QImage(m_rgbImg.data, m_rgbImg.cols, m_rgbImg.rows,
                        m_rgbImg.step, QImage::Format_RGB888).copy());
}

void Camera::entryFaceMode()
{
    if(detectFace())
    {
        emit sendEntryFace(m_originImg.clone());
        setMode(Mode::None);
    }
}

void Camera::qrMode()
{
    std::vector<cv::Point> qrPoints;
    std::string decodedQR =
        m_qrModel.detectAndDecode(m_rgbImg, qrPoints);
    if(!qrPoints.empty())
    {
        std::vector<std::vector<cv::Point>> contours{qrPoints};
        cv::polylines(m_rgbImg, contours, true, cv::Scalar(255, 0, 0), 2);
        emit sendDecodedQR(decodedQR);
        setMode(Mode::None);
    }
}

void Camera::registMode()
{
    if(detectFace())
    {
        m_faceRegist.push_back(m_originImg.clone());
    }

    if(m_faceRegist.size() >= 90)
    {
        emit sendRegistFace(m_faceRegist);
        setMode(Mode::None);
    }
}

bool Camera::detectFace()
{
    cv::Mat gray;
    cv::cvtColor(m_rgbImg, gray, cv::COLOR_BGR2GRAY);
    cv::equalizeHist(gray, gray);

    std::vector<cv::Rect> faces;
    m_faceModel.detectMultiScale
        (gray, faces, 1.1, 4, 0, cv::Size(300, 300));

    for(const auto& rect : faces){
        cv::rectangle(m_rgbImg, rect, cv::Scalar(0, 255, 0), 2);
    }

    return !faces.empty();
}
