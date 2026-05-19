cmake_minimum_required(VERSION 3.16)
project(AIGame LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
  ftxui
  GIT_REPOSITORY https://gitee.com/mirrors/FTXUI.git
  GIT_TAG v5.0.0
)

FetchContent_MakeAvailable(ftxui)

add_executable(AIGame
    src/main.cpp
    src/snake.cpp
)

target_link_libraries(AIGame PRIVATE
    ftxui::component
    ftxui::dom
    ftxui::screen
)


target_include_directories(AIGame PRIVATE ${PROJECT_SOURCE_DIR}/src)
