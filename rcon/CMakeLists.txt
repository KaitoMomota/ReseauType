file(GLOB_RECURSE rcon_src CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp
)

add_executable(rcon ${rcon_src})
target_include_directories(rcon PRIVATE ${PROJECT_ROOT})
target_link_libraries(rcon PRIVATE network)
