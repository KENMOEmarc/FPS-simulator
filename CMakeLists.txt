cmake_minimum_required(VERSION 4.4)
project(Team C)

set(CMAKE_C_STANDARD 11)

include_directories(.)

add_executable(Team
        main.c
        team.c
        team.h)
