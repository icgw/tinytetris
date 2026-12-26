cmake_minimum_required(VERSION 3.16)
project(tinytetris_ftxui LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 引入 FTXUI
include(FetchContent)
FetchContent_Declare(
    ftxui
    GIT_REPOSITORY https://github.com/ArthurSonzogni/FTXUI.git
    GIT_TAG        main
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(ftxui)

# 可执行文件
add_executable(tinytetris tinytetris-commented.cpp)

target_link_libraries(tinytetris PRIVATE ftxui::ftxui)

# 可选：开启警告
target_compile_options(tinytetris PRIVATE -Wall -Wextra)