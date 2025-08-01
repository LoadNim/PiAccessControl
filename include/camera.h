#ifndef CAMERA_H
#define CAMERA_H

#include <QObject>
#include <QTimer>
#include <QElapsedTimer>
#include <QDebug>
#include <QImage>
#include <opencv2/opencv.hpp>

class Camera : public QObject
{
    Q_OBJECT

public:
    enum class Mode {None, EntryFace, QR, Regist};
    Camera(QObject* parent = nullptr);
    void entryFaceMode();
    void qrMode();
    void registMode();
    bool detectFace();

signals:
    void displayFrame(QImage);
    void sendEntryFace(cv::Mat);
    void sendRegistFace(std::vector<cv::Mat>);
    void sendDecodedQR(std::string);
    void timeOut();

public slots:
    void setMode(Mode m);

private slots:
    void cameraLoop();

private:
    Mode m_mode {Mode::None};
    QTimer* m_frameTimer;
    QElapsedTimer m_cameraTimer;

    cv::Mat m_originImg;
    cv::Mat m_rgbImg;
    std::vector<cv::Mat> m_faceRegist;

    cv::VideoCapture m_cam;
    cv::CascadeClassifier m_faceModel;
    cv::QRCodeDetector m_qrModel;
};

#endif // CAMERA_H
