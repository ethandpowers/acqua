cmake_minimum_required(VERSION 3.15)

project(acqua VERSION 0.1 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(acqua main.cpp AddressMap.cpp)

target_compile_options(acqua PRIVATE
    $<$<COMPILE_LANGUAGE:CXX>:-Wall -Wextra>
)

include(FetchContent)

FetchContent_Declare(
    yaml-cpp
    GIT_REPOSITORY https://github.com/jbeder/yaml-cpp.git
    GIT_TAG        yaml-cpp-0.9.0
)

FetchContent_MakeAvailable(yaml-cpp)

target_link_libraries(
    acqua
    PRIVATE
    yaml-cpp::yaml-cpp)
