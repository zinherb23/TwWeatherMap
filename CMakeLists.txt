cmake_minimum_required(VERSION 3.21)

project(TwWeatherMap VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Every module used here is in Qt's default install. (No Qt Charts needed.)
find_package(Qt6 6.4 REQUIRED COMPONENTS Core Widgets Network Test)

# Turns on AUTOMOC (runs moc for classes with Q_OBJECT) and AUTORCC (resources).
qt_standard_project_setup()

if(MSVC)
    # /utf-8 makes MSVC read the source as UTF-8, so Chinese text like
    # "陽明山" compiles correctly on a Traditional Chinese Windows.
    add_compile_options(/W4 /utf-8)
else()
    add_compile_options(-Wall -Wextra)
endif()

enable_testing()

# --- twcore: the non-UI code (data, parsing, network, model) -----------------
# It has no widgets, so the unit tests can use it without opening a window.
qt_add_library(twcore STATIC
    src/core/Observation.h
    src/core/GeoProjection.h    src/core/GeoProjection.cpp
    src/core/CwaParser.h        src/core/CwaParser.cpp
    src/core/WeatherService.h   src/core/WeatherService.cpp
    src/core/StationModel.h     src/core/StationModel.cpp
)
target_link_libraries(twcore PUBLIC Qt6::Core Qt6::Network)
target_include_directories(twcore PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_compile_definitions(twcore PRIVATE TW_CONFIG_FILE="${CMAKE_CURRENT_SOURCE_DIR}/config.ini")

# --- the app ------------------------------------------------------------------
qt_add_executable(tw_weather_map WIN32 MACOSX_BUNDLE
    src/main.cpp
    src/ui/MainWindow.h      src/ui/MainWindow.cpp
    src/ui/MapView.h         src/ui/MapView.cpp
    src/ui/StationMarker.h   src/ui/StationMarker.cpp
)

# Qt Resource System: these files are compiled INTO the .exe.
# In code you open them with paths starting ":/", e.g. ":/resources/images/taiwan.png".
qt_add_resources(tw_weather_map "app_assets"
    PREFIX "/"
    FILES
        resources/images/taiwan.png
        resources/data/sample_observation.json
)

target_link_libraries(tw_weather_map PRIVATE twcore Qt6::Widgets)

add_subdirectory(tests)
