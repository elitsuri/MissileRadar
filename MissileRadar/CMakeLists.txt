cmake_minimum_required(VERSION 3.16)
project(MissileTracker VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 COMPONENTS Core Gui Widgets QUIET)
if (NOT Qt6_FOUND)
    find_package(Qt5 5.15 REQUIRED COMPONENTS Core Gui Widgets)
endif()

set(PROJECT_SOURCES
    main.cpp
    Missile.h
    Missile.cpp
    MissileFactory.h
    MissileFactory.cpp
    ITrackingStrategy.h
    SimpleDistanceStrategy.h
    SimpleDistanceStrategy.cpp
    AltitudeSensitiveStrategy.h
    AltitudeSensitiveStrategy.cpp
    Tracker.h
    Tracker.cpp
    SimulationConfig.h
    SimulationConfig.cpp
    Simulation.h
    Simulation.cpp
    MissileListModel.h
    MissileListModel.cpp
    RadarWidget.h
    RadarWidget.cpp
    MainWindow.h
    MainWindow.cpp
)

add_executable(MissileTracker ${PROJECT_SOURCES})

if (Qt6_FOUND)
    target_link_libraries(MissileTracker PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets)
else()
    target_link_libraries(MissileTracker PRIVATE Qt5::Core Qt5::Gui Qt5::Widgets)
endif()
