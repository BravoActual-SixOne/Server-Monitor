cmake_minimum_required(VERSION 3.16)
project(ServerMonitor LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)   # ← Генерация ui_*.h
set(CMAKE_AUTORCC ON)

# Подключаем Qt6 Core + Widgets + Sql
find_package(Qt6 REQUIRED COMPONENTS Core Widgets Sql)

# Исходники
set(SOURCES
    main.cpp
    servermonitor.cpp
    servermonitor.h
    # ← Обязательно!
)

# Создаём исполняемый файл
add_executable(ServerMonitor ${SOURCES}
    servermonitor.ui)

# Линкуем Qt6
target_link_libraries(ServerMonitor PRIVATE Qt6::Core Qt6::Widgets Qt6::Sql)
