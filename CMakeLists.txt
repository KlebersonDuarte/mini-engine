cmake_minimum_required(VERSION 3.20)
project(MiniEnginePython LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# FetchContent baixa as dependências na primeira configuração; exige internet nesse momento.
include(FetchContent)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
set(BUILD_TESTING OFF CACHE BOOL "" FORCE)
FetchContent_Declare(raylib GIT_REPOSITORY https://github.com/raysan5/raylib.git GIT_TAG 5.5)
FetchContent_MakeAvailable(raylib)

find_package(Python3 3.10 COMPONENTS Interpreter Development REQUIRED)
FetchContent_Declare(pybind11 GIT_REPOSITORY https://github.com/pybind/pybind11.git GIT_TAG v2.13.6)
FetchContent_MakeAvailable(pybind11)

add_executable(mini_engine src/main.cpp)
target_link_libraries(mini_engine PRIVATE raylib pybind11::embed)
target_compile_definitions(mini_engine PRIVATE SCRIPT_DIR="${CMAKE_CURRENT_SOURCE_DIR}/scripts")
if(WIN32)
  target_link_libraries(mini_engine PRIVATE winmm)
endif()
