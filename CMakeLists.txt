cmake_minimum_required(VERSION 3.16)
project(rv32i_sim CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(rv32i_sim
    main.cpp
    conversion.cpp
    memory.cpp
    SingleStageDecode.cpp
    SingleStageExecution.cpp
    FiveStageDecode.cpp
    FiveStageExecution.cpp
)
