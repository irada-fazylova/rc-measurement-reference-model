cmake_minimum_required(VERSION 3.16)

project(rc_measurement_reference_model VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(rc_simulation
    src/main.cpp
    src/ADCModel.cpp
    src/CSVWriter.cpp
    src/IdealRCModel.cpp
    src/RCMeasurementSimulation.cpp
    src/TauEstimator.cpp
)

target_include_directories(rc_simulation PRIVATE include)