cmake_minimum_required(VERSION 3.23)

project(rrs_route_editor LANGUAGES C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_executable(rrs_route_editor)

target_sources(rrs_route_editor
    PRIVATE
        src/main.c

    PRIVATE
        FILE_SET HEADERS
        BASE_DIRS
            include
        FILES
)

target_compile_options(rrs_route_editor PRIVATE -Wall -Wextra -Wpedantic)
