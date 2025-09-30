cmake_minimum_required(VERSION 4.0)
project(LabWork1 C)

set(CMAKE_C_STANDARD 11)

add_executable(LabWork1 main.c
        book_collection.h
        book_collection.c
        library_logic.h
        library_logic.c
        user_interface.h
        user_interface.c)
