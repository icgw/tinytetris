cmake_minimum_required(VERSION 3.16)
project(tetris_ftxui VERSION 1.1.0 LANGUAGES CXX)

# ---------- 默认构建类型 ----------
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Release 下开启优化并剥离符号（GCC/Clang）
add_compile_options($<$<CONFIG:Release>:-O2>)
if(UNIX AND NOT APPLE)
    add_link_options($<$<CONFIG:Release>:-s>)
endif()

# 已下载的内容不再检查远程更新，加速重复配置
set(FETCHCONTENT_UPDATES_DISCONNECTED ON CACHE BOOL "" FORCE)

# 引入 FTXUI
include(FetchContent)
FetchContent_Declare(
    ftxui
    GIT_REPOSITORY https://github.com/ArthurSonzogni/FTXUI.git
    GIT_TAG        main
    GIT_SHALLOW    TRUE
)

# 禁用 FTXUI 自身的安装规则
set(FTXUI_ENABLE_INSTALL OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(ftxui)

# 选择要编译的版本，默认 oop
set(VARIANT "oop" CACHE STRING "Which variant to build: oop | tiny")
set_property(CACHE VARIANT PROPERTY STRINGS oop tiny)

if(VARIANT STREQUAL "oop")
    set(SOURCES src/main.cpp src/tetris_game.cpp src/board.cpp)
elseif(VARIANT STREQUAL "tiny")
    set(SOURCES tinytetris-commented.cpp)
else()
    message(FATAL_ERROR "Unknown VARIANT '${VARIANT}'. Use oop or tiny.")
endif()

# 可执行文件
add_executable(tetris_${VARIANT} ${SOURCES})

if(VARIANT STREQUAL "oop")
    # 头文件搜索路径：src/ 下的 .h 可直接 #include "tetris_game.h"
    target_include_directories(tetris_${VARIANT} PRIVATE src)
    target_link_libraries(tetris_${VARIANT} PRIVATE ftxui::component ftxui::dom ftxui::screen)
elseif(VARIANT STREQUAL "tiny")
    target_link_libraries(tetris_${VARIANT} PRIVATE ftxui::ftxui)
endif()

# 开启警告并对 MSVC 编译期添加相应依赖库到bin目录
if(MSVC)
    target_compile_options(tetris_${VARIANT} PRIVATE /W4)
    set(CMAKE_INSTALL_SYSTEM_RUNTIME_LIBS_SKIP TRUE)
    include(InstallRequiredSystemLibraries)
    if(CMAKE_INSTALL_SYSTEM_RUNTIME_LIBS)
        install(FILES ${CMAKE_INSTALL_SYSTEM_RUNTIME_LIBS} DESTINATION bin)
    endif()
else()
    target_compile_options(tetris_${VARIANT} PRIVATE -Wall -Wextra)
endif()

# ---------- 安装规则 ----------
install(TARGETS tetris_${VARIANT}
    RUNTIME DESTINATION bin
)

# ---------- CPack 打包 ----------
set(CPACK_PACKAGE_NAME "tetris_ftxui")
set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")
set(CPACK_GENERATOR "TGZ;ZIP")

# 包文件名包含系统名和处理器架构
set(CPACK_PACKAGE_FILE_NAME
    "${CPACK_PACKAGE_NAME}-${CPACK_PACKAGE_VERSION}-${CMAKE_SYSTEM_NAME}-${CMAKE_SYSTEM_PROCESSOR}"
)

include(CPack)