cmake_minimum_required(VERSION 3.10)
project(rubiks_cube_solver)
set(CMAKE_CXX_STANDARD 17)

add_executable(rubiks_cube_solver
    main.cpp
)

target_include_directories(rubiks_cube_solver PRIVATE .)

