cmake_minimum_required(VERSION 3.23)

project(rrs_route_editor LANGUAGES C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

find_package(Vulkan REQUIRED)
find_package(volk CONFIG REQUIRED)
find_package(VulkanMemoryAllocator CONFIG REQUIRED)
find_package(SDL3 CONFIG REQUIRED)
find_package(LibXml2 CONFIG REQUIRED)

add_executable(rrs_route_editor)

target_sources(rrs_route_editor
    PRIVATE
        src/Application.c
        src/main.c
        src/Settings.c
        src/WindowSettings.c
        src/xml_funcs.c

    PRIVATE
        FILE_SET HEADERS
        BASE_DIRS
            include
        FILES
            include/rrs_route_editor/Application.h
            include/rrs_route_editor/Settings.h
            include/rrs_route_editor/WindowSettings.h
            include/rrs_route_editor/xml_funcs.h
)

target_link_libraries(rrs_route_editor PRIVATE
    Vulkan::Vulkan
    volk::volk
    GPUOpen::VulkanMemoryAllocator
    SDL3::SDL3
    LibXml2::LibXml2
)

target_compile_options(rrs_route_editor PRIVATE -Wall -Wextra -Wpedantic)
