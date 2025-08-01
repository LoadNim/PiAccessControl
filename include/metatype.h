#ifndef METATYPE_H
#define METATYPE_H

#include <QString>
#include <QMetaType>
#include <variant>
#include <opencv2/opencv.hpp>

// 위젯 식별자
enum class WidgetId {Main, Entry, Regist, QR, VideoFace, VideoQR, VideoRegist};

// 전송 데이터 타입
struct VisitorInfo
{
    QString dong{};
    QString ho{};
    QString purpose;
    QString phone;
};
Q_DECLARE_METATYPE(VisitorInfo)

struct RegisterInfo
{
    QString dong{};
    QString ho{};
    QString phone;
};
Q_DECLARE_METATYPE(RegisterInfo)

using WidgetData = std::variant<
    std::monostate,     // 데이터 없음
    VisitorInfo,        // 방문자 정보
    RegisterInfo        // 등록자 정보
    >;
Q_DECLARE_METATYPE(WidgetData)

// 위젯 전환 요청
struct WidgetRequest
{
    WidgetId id;
    WidgetData data = std::monostate{};
};
Q_DECLARE_METATYPE(WidgetRequest)

using MatVec = std::vector<cv::Mat>;

#endif // METATYPE_H
