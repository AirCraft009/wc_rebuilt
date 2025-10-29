cmake_minimum_required(VERSION 4.0)
project(wc_rebuilt C)

set(CMAKE_C_STANDARD 23)

add_executable(wc_rebuilt main.c
        includes/easyargs.h)
