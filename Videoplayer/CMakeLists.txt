cmake_minimum_required(VERSION 3.16)
set(CMAKE_TOOLCHAIN_FILE "D:/Pc/Programing/qt/vcpkg/scripts/buildsystems/vcpkg.cmake" CACHE STRING "")
project(Videoplayer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets Multimedia MultimediaWidgets)

add_executable(${PROJECT_NAME} 
    main.cpp 
    backend.h 
    backend.cpp 
    frontend.h 
    frontend.cpp
)

target_link_libraries(${PROJECT_NAME} PRIVATE 
    Qt6::Widgets 
    Qt6::Multimedia 
    Qt6::MultimediaWidgets
)

# В самый конец файла
if(WIN32)
    set_target_properties(${PROJECT_NAME} PROPERTIES 
        VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}"
    )
    # Команда для автоматического копирования зависимостей vcpkg
    set(VCPKG_APPLOCAL_DEPS ON CACHE BOOL "" FORCE)
endif()
