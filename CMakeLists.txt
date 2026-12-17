cmake_minimum_required(VERSION 3.13)

project(c-compiler C CXX)

file(GLOB sources "${PROJECT_SOURCE_DIR}/src/*.c")

add_executable(koobskompiler ${sources})    
add_compile_options("-Wall" "-Werror")
# GTest
enable_testing()
add_subdirectory("test")