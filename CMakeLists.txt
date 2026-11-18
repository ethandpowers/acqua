cmake_minimum_required(VERSION 3.15)

project(project-faux VERSION 0.1 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(acqua main.cpp)

target_compile_options(acqua PRIVATE
    $<$<COMPILE_LANGUAGE:CXX>:-Wall -Wextra>
)
