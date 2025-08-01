cmake_minimum_required(VERSION 3.19)
project(PiAccessControl LANGUAGES CXX)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

# OpenCV 패키지 검색
find_package(OpenCV REQUIRED)

# include 디렉토리 정리
set(INCLUDE_DIR ${PROJECT_SOURCE_DIR}/include)
set(INCLUDE_CAMERA ${INCLUDE_DIR}/camera)
set(INCLUDE_RECOGNITION ${INCLUDE_DIR}/recognition)
set(INCLUDE_UI ${INCLUDE_DIR}/ui)

# src 디렉토리 정리
set(SRC_DIR ${PROJECT_SOURCE_DIR}/src)
set(SRC_CAMERA ${SRC_DIR}/camera)
set(SRC_RECOGNITION ${SRC_DIR}/recognition)
set(SRC_UI ${SRC_DIR}/ui)

# ui 디렉토리 정리
set(UI_DIR ${PROJECT_SOURCE_DIR}/ui)

qt_add_executable(PiAccessControl
    WIN32 MACOSX_BUNDLE

    # UI
    ${UI_DIR}/mainwindow.ui
    ${UI_DIR}/keypad.ui
    ${UI_DIR}/widgetmain.ui
    ${UI_DIR}/widgetentry.ui
    ${UI_DIR}/widgetregist.ui
    ${UI_DIR}/widgetqr.ui
    ${UI_DIR}/widgetvideo.ui

    # include
    ${INCLUDE_DIR}/mainwindow.h
    ${INCLUDE_DIR}/metatype.h
    ${INCLUDE_DIR}/camera.h

    ${INCLUDE_UI}/widgetmain.h
    ${INCLUDE_UI}/widgetentry.h
    ${INCLUDE_UI}/keypad.h
    ${INCLUDE_UI}/widgetregist.h
    ${INCLUDE_UI}/widgetqr.h
    ${INCLUDE_UI}/widgetvideo.h

    # src
    ${SRC_DIR}/main.cpp
    ${SRC_DIR}/mainwindow.cpp
    ${SRC_DIR}/camera.cpp
    ${SRC_DIR}/metatype.cpp

    ${SRC_UI}/widgetmain.cpp
    ${SRC_UI}/widgetentry.cpp
    ${SRC_UI}/keypad.cpp
    ${SRC_UI}/widgetregist.cpp
    ${SRC_UI}/widgetqr.cpp
    ${SRC_UI}/widgetvideo.cpp
)

set_target_properties(PiAccessControl PROPERTIES
    AUTOUIC_SEARCH_PATHS "${PROJECT_SOURCE_DIR}/ui"
)

# 헤더 파일 경로 설정
target_include_directories(PiAccessControl PRIVATE
    ${INCLUDE_DIR}
    ${INCLUDE_CAMERA}
    ${INCLUDE_RECOGNITION}
    ${INCLUDE_UI}
    ${OpenCV_INCLUDE_DIRS}
)

# 라이브러리 링크 설정
target_link_libraries(PiAccessControl
    PRIVATE
        Qt::Core
        Qt::Widgets
        ${OpenCV_LIBS}
)

include(GNUInstallDirs)

install(TARGETS PiAccessControl
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET PiAccessControl
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
