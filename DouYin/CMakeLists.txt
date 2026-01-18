cmake_minimum_required(VERSION 3.16)
project(DouyinVideoList VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 启用自动MOC、UIC和RCC处理
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

set(SOURCES
    main.cpp
    mainwindow.cpp
    videolistmodel.cpp
    videodelegate.cpp
)

set(HEADERS
    mainwindow.h
    videolistmodel.h
    videodelegate.h
)

set(UI_FILES
)

set(QML_FILES
)

qt_add_executable(DouyinVideoList
    ${SOURCES}
    ${HEADERS}
    ${UI_FILES}
)

target_link_libraries(DouyinVideoList PRIVATE
    Qt6::Core
    Qt6::Widgets
)

# 复制QSS文件到构建目录
file(COPY ${CMAKE_SOURCE_DIR}/style.qss DESTINATION ${CMAKE_BINARY_DIR})

