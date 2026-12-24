cmake_minimum_required(VERSION 4.4)
project(Raiting_KPI)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)


find_package(Qt6 COMPONENTS
        Core
        Gui
        Widgets
        Network
        REQUIRED)

add_executable(Raiting_KPI main.cpp MainWindow.cpp MainWindow.h resources.qrc app.rc)
target_link_libraries(Raiting_KPI
        Qt::Core
        Qt::Gui
        Qt::Widgets
        Qt::Network
)

if (WIN32)
    find_program(WINDEPLOYQT_EXECUTABLE windeployqt HINTS "C:/msys64/ucrt64/bin")
    if (WINDEPLOYQT_EXECUTABLE)
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                COMMAND "${WINDEPLOYQT_EXECUTABLE}"
                --no-translations
                "$<TARGET_FILE:${PROJECT_NAME}>"
        )
    endif ()
endif ()