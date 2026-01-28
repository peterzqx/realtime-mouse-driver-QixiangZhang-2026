
cmake_minimum_required(VERSION 3.10)
project(RealtimeMouseDriver)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Add all source files
add_executable(MouseDriverDemo
    main.cpp
    MouseDriver.cpp
)

# Link threading library (required for Linux std::thread)
find_package(Threads REQUIRED)
target_link_libraries(MouseDriverDemo Threads::Threads)
