cmake_minimum_required(VERSION 3.10)
project(Car_simulation)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

include_directories(include)

set(SOURCES
    src/Car.cpp
    src/Controller.cpp
    src/Sensor.cpp
    src/nn.cpp
)

add_executable(main apps/main.cpp ${SOURCES})

target_link_libraries(main sfml-graphics sfml-window sfml-system)
