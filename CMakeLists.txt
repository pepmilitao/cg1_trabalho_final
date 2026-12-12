cmake_minimum_required(VERSION 3.16)
project(CG1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(raylib CONFIG REQUIRED)
find_package(Threads REQUIRED)

file(GLOB_RECURSE PROJETO_SOURCES CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/main.cpp"
)

add_executable(CG1 ${PROJETO_SOURCES})

target_include_directories(CG1 PRIVATE
    "${PROJECT_SOURCE_DIR}/include"
)

target_compile_options(CG1 PRIVATE
    -O3
    -march=native
)

target_link_libraries(CG1 PRIVATE raylib Threads::Threads)
