
cmake_minimum_required(VERSION 3.25)

project(MyRaylibProject LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(RAYLIB REQUIRED IMPORTED_TARGET raylib)

add_executable(${PROJECT_NAME}
    src/main.cpp
    src/physics.cpp
)

target_link_libraries(${PROJECT_NAME}
    PRIVATE PkgConfig::RAYLIB
)
