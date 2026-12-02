cmake_minimum_required(VERSION 3.15)

if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

set(HTTPLIB_USE_ZSTD_IF_AVAILABLE OFF CACHE BOOL "" FORCE)
set(HTTPLIB_USE_ZLIB_IF_AVAILABLE OFF CACHE BOOL "" FORCE)
set(HTTPLIB_USE_OPENSSL_IF_AVAILABLE OFF CACHE BOOL "" FORCE)

project(acqua VERSION 0.1 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(acqua main.cpp DeviceMap.cpp ModbusSource.cpp Measurement.cpp AcquaConfig.cpp Registry.cpp MeasurementQueue.cpp SourceRunner.cpp SinkRunner.cpp HttpSink.cpp MariadbInstantSink.cpp)

target_compile_options(acqua PRIVATE
    $<$<COMPILE_LANGUAGE:CXX>:-Wall -Wextra>
)


find_package(PkgConfig REQUIRED)
pkg_check_modules(LIBMODBUS REQUIRED IMPORTED_TARGET libmodbus)

include(FetchContent)

FetchContent_Declare(
    yaml-cpp
    GIT_REPOSITORY https://github.com/jbeder/yaml-cpp.git
    GIT_TAG        yaml-cpp-0.9.0
)
FetchContent_MakeAvailable(yaml-cpp)

FetchContent_Declare(
  httplib
  GIT_REPOSITORY https://github.com/yhirose/cpp-httplib.git
  GIT_TAG v0.67.0
)
FetchContent_MakeAvailable(httplib)

FetchContent_Declare(
    json
    URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz
)
FetchContent_MakeAvailable(json)

include(ExternalProject)
ExternalProject_Add(mariadbcpp_ext
    GIT_REPOSITORY https://github.com/mariadb-corporation/mariadb-connector-cpp.git
    GIT_TAG        1.1.9
    GIT_SHALLOW    TRUE
    GIT_SUBMODULES_RECURSE TRUE
    PREFIX         ${CMAKE_BINARY_DIR}/_deps/mariadbcpp
    CMAKE_ARGS
        -DCMAKE_BUILD_TYPE=Release
        -DCMAKE_POLICY_VERSION_MINIMUM=3.5
        -DWITH_UNIT_TESTS=OFF
    INSTALL_COMMAND ""
    BUILD_BYPRODUCTS
        <BINARY_DIR>/libmariadbcpp.a
        <BINARY_DIR>/libmariadb/libmariadb/libmariadbclient.a
)
ExternalProject_Get_Property(mariadbcpp_ext SOURCE_DIR BINARY_DIR)

find_package(Threads REQUIRED)
find_package(OpenSSL REQUIRED) # Connector/C forces TLS on

add_library(mariadbcpp INTERFACE)
add_dependencies(mariadbcpp mariadbcpp_ext)
target_include_directories(mariadbcpp SYSTEM INTERFACE ${SOURCE_DIR}/include)
target_compile_definitions(mariadbcpp INTERFACE MARIADB_STATIC_LINK)
target_link_libraries(mariadbcpp INTERFACE
    ${BINARY_DIR}/libmariadbcpp.a
    ${BINARY_DIR}/libmariadb/libmariadb/libmariadbclient.a
    OpenSSL::SSL OpenSSL::Crypto
    Threads::Threads
    ${CMAKE_DL_LIBS})

target_link_libraries(
    acqua
    PRIVATE
    yaml-cpp::yaml-cpp
    PkgConfig::LIBMODBUS
    httplib::httplib
    nlohmann_json::nlohmann_json
    mariadbcpp)
