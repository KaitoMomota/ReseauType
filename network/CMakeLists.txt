file(GLOB_RECURSE network_src CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp
)

add_library(network STATIC ${network_src})

target_include_directories(network PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
)
target_link_libraries(network PUBLIC ZLIB::ZLIB)
