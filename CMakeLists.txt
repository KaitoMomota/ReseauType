cmake_minimum_required(VERSION 3.20)
project(ReseauType LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(PROJECT_ROOT ${CMAKE_CURRENT_SOURCE_DIR})

option(RESEAUTYPE_BUILD_EXAMPLES "Build the examples" ON)
option(RESEAUTYPE_BUILD_RCON "Build the RCON client" ON)

find_package(ZLIB REQUIRED)

add_subdirectory(network)

if(RESEAUTYPE_BUILD_RCON)
    add_subdirectory(rcon)
endif()

if(RESEAUTYPE_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()
