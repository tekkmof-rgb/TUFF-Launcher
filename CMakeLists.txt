cmake_minimum_required(VERSION 3.24)
project(TUFFControlCenter VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 6.6 REQUIRED COMPONENTS Quick QuickControls2)
qt_standard_project_setup(REQUIRES 6.6)

qt_add_executable(TUFF WIN32
    src/main.cpp
)

qt_add_qml_module(TUFF
    URI TUFF
    VERSION 1.0
    QML_FILES
        qml/Main.qml
)

target_link_libraries(TUFF PRIVATE
    Qt6::Quick
    Qt6::QuickControls2
)

if(WIN32)
    target_compile_definitions(TUFF PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN)
endif()
