cmake_minimum_required(VERSION 3.20)
project(tplay LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS On)

find_package(PkgConfig REQUIRED)
pkg_check_modules(FFMPEG REQUIRED IMPORTED_TARGET
    libavformat libavcodec libavutil libswscale libswresample
)

include(FetchContent)
FetchContent_Declare(ftxui
    GIT_REPOSITORY https://github.com/ArthurSonzogni/FTXUI.git
    GIT_TAG 5cfed50702f52d51c1b189b5f97f8beaf5eaa2a6 # v6.1.9
)
FetchContent_MakeAvailable(ftxui)

add_executable(tplay src/main.cpp src/tplay.cpp)
set_target_properties(tplay PROPERTIES
    CXX_STANDARD 23
    CXX_STANDARD_REQUIRED YES
    CXX_EXTENSIONS NO
)
target_link_libraries(tplay PRIVATE
    PkgConfig::FFMPEG
    ftxui::component
    ftxui::dom
    ftxui::screen
)
