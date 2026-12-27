cmake_minimum_required(VERSION 3.21)

project(TicTacToe VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS Widgets)

add_executable(TicTacToe WIN32
    src/main.cpp

    src/config/Constants.h

    src/core/GameEngine.h
    src/core/GameEngine.cpp

    src/core/ComputerAI.h
    src/core/ComputerAI.cpp

    src/core/ScoreManager.h
    src/core/ScoreManager.cpp

    src/ui/MainWindow.h
    src/ui/MainWindow.cpp

    resources/resources.qrc
)

target_include_directories(TicTacToe PRIVATE src)

target_link_libraries(TicTacToe PRIVATE Qt6::Widgets)

if(MSVC)
    target_compile_options(TicTacToe PRIVATE
        /W4
        /permissive-
        /utf-8
    )
endif()

install(TARGETS TicTacToe
    RUNTIME DESTINATION .
)