cmake_minimum_required(VERSION 3.16)

project(ColibriClient VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(ColibriClient
    main.cpp
    device_client.h
    device_client.cpp
    json_helpers.h
)

target_link_libraries(ColibriClient PRIVATE ws2_32)
target_link_options(ColibriClient PRIVATE -static)

install(TARGETS ColibriClient
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
