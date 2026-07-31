cmake_minimum_required(VERSION 3.16)

project(TDABrowser VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS
    Widgets
    WebEngineWidgets
)

qt_standard_project_setup()

qt_add_executable(TDABrowser
    src/main.cpp
    src/MainWindow.cpp
    src/MainWindow.h
    src/BrowserTab.cpp
    src/BrowserTab.h
    src/BrowserPage.cpp
    src/BrowserPage.h
)

target_link_libraries(TDABrowser PRIVATE
    Qt6::Widgets
    Qt6::WebEngineWidgets
)
