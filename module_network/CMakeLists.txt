set(NETWORK_SOURCES
    tcp_server.cpp
    tcp_client.cpp
)

set(NETWORK_HEADERS
    tcp_server.h
    tcp_client.h
    net_const.h
)

add_library(network STATIC
    ${NETWORK_SOURCES}
    ${NETWORK_HEADERS}
)

target_link_libraries(network PUBLIC
    Qt6::Core
    Qt6::Network
)

target_include_directories(network PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/database
)
