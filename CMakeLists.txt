cmake_minimum_required(VERSION 4.0)
project(cppOOPproj)

set(CMAKE_CXX_STANDARD 20)

add_executable(cppOOPproj main.cpp
        Table.cpp
        Table.h
        Student.cpp
        Student.h
        Item.cpp
        Item.h
        View.cpp
        View.h
        DataPackage.cpp
        DataPackage.h
        mainView.cpp
        mainView.h
        ShowAllView.cpp
        ShowAllView.h
        EditView.cpp
        EditView.h
        AddView.cpp
        AddView.h
        DeleteView.cpp
        DeleteView.h
        ShowByHeightView.cpp
        ShowByHeightView.h
        Router.cpp
        Router.h)

# 把源码目录的 students.txt 路径作为编译期宏注入，避免 CLion 工作目录是
# cmake-build-debug 时找不到文件
target_compile_definitions(cppOOPproj PRIVATE
        STUDENTS_PATH="${CMAKE_SOURCE_DIR}/students.txt")

# 让根目录和 Views/ 都能直接用 #include "xxx.h"
target_include_directories(cppOOPproj PRIVATE
        ${CMAKE_SOURCE_DIR}
        ${CMAKE_SOURCE_DIR}/Views)
