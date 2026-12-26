cmake_minimum_required(VERSION 3.16)

project(LocalFirstTelemetry)

#enforce c++20
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

#automatically gather all .cpp files in src/
#file(GLOB_RECURSE SOURCES "src/*.cpp")

#create the executable
add_executable(telemetry_app
    src/main.cpp
    src/telemetryEngine.cpp
    src/telemetryStorage.cpp
)

#tell the compiler where to find header files (.hpp)
target_include_directories(telemetry_app PRIVATE include)

find_package(Threads REQUIRED)

target_link_libraries(telemetry_app
    PRIVATE Threads::Threads
)

target_compile_options(telemetry_app
    PRIVATE -Wall -Wextra -Wpedantic
)