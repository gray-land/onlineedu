set(THREAD_POOL_SOURCES
    thread_pool.cpp
    db_task.cpp
    net_task.cpp
    file_task.cpp
)

set(THREAD_POOL_HEADERS
    task_base.h
    thread_pool.h
    db_task.h
    net_task.h
    file_task.h
)

add_library(thread_pool STATIC
    ${THREAD_POOL_SOURCES}
    ${THREAD_POOL_HEADERS}
)

target_link_libraries(thread_pool PUBLIC
    Qt6::Core
    Qt6::Sql
    Qt6::Network
)

target_include_directories(thread_pool PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/../base_tool
    ${CMAKE_CURRENT_SOURCE_DIR}/../database
    ${CMAKE_CURRENT_SOURCE_DIR}/../module_network
)