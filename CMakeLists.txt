cmake_minimum_required(VERSION 3.16)
project(ReFlashreader CXX)
set(CMAKE_CXX_STANDARD 17)
find_package(Qt6 REQUIRED COMPONENTS Widgets)
add_executable(ReFlashreader main.cpp
        UI/theme.h
        UI/theme.h
        UI/screens.h
        UI/reader.h
        navigation.h)
target_link_libraries(ReFlashreader PRIVATE Qt6::Widgets)
