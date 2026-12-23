add_executable(echo_server echo/server.cpp)
target_link_libraries(echo_server PRIVATE network)

add_executable(echo_client echo/client.cpp)
target_link_libraries(echo_client PRIVATE network)
