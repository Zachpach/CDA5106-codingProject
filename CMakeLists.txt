cmake_minimum_required(VERSION 4.2)
project(codingProject)

set(CMAKE_CXX_STANDARD 14)

include_directories(src)

add_executable(codingProject
        src/bitCounter.cpp
        src/bitCounter.h
        src/main.cpp
        src/GShare.cpp
        src/GShare.h
        src/BiModel.cpp
        src/BiModel.h
        src/Hybrid.cpp
        src/Hybrid.h
        src/predictionTable.cpp
        src/predictionTable.h)
