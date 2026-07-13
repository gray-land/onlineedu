cmake_minimum_required(VERSION 3.20)
project(OnlineEduPlatform)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_INCLUDE_CURRENT_DIR ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

set(Qt6_DIR "D:/Qt/6.11.1/mingw_64/lib/cmake/Qt6" CACHE PATH "Qt6 installation directory")

find_package(Qt6 REQUIRED COMPONENTS
    Core
    Gui
    Widgets
    Sql
    Multimedia
    MultimediaWidgets
    Network
)



file(GLOB ALL_UI_FILES
    ${CMAKE_SOURCE_DIR}/module_*/*.ui
)

add_executable(OnlineEduPlatform
    main.cpp
    base_tool/file_util.cpp
    base_tool/msg_encode.cpp
    database/db_manager.cpp
    database/dao_user.cpp
    database/dao_course.cpp
    database/dao_homework.cpp
    database/dao_danmu.cpp
    database/dao_record_file.cpp
    database/dao_live_stream.cpp
    module_login/login_verify.cpp
    module_login/login_window.cpp
    module_course_mgr/course_service.cpp
    module_course_mgr/course_create_dialog.cpp
    module_main_window/main_window.cpp
    module_main_window/live_stream_dialog.cpp
    module_homework/homework_submit_dialog.cpp
    module_homework/homework_correct_service.cpp
    module_homework/homework_correct_dialog.cpp
    module_homework/homework_view_dialog.cpp
    media_stream/audio_video_capture.h
    media_stream/audio_video_capture.cpp
    media_stream/stream_recorder.h
    media_stream/stream_recorder.cpp
    media_stream/stream_player.h
    media_stream/stream_player.cpp
    ${ALL_UI_FILES}
)

target_include_directories(OnlineEduPlatform PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/base_tool
    ${CMAKE_CURRENT_SOURCE_DIR}/database
    ${CMAKE_CURRENT_SOURCE_DIR}/module_login
    ${CMAKE_CURRENT_SOURCE_DIR}/module_course_mgr
    ${CMAKE_CURRENT_SOURCE_DIR}/module_main_window
    ${CMAKE_CURRENT_SOURCE_DIR}/module_homework
    ${CMAKE_CURRENT_SOURCE_DIR}/media_stream
)

target_link_libraries(OnlineEduPlatform PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Sql
    Qt6::Multimedia
    Qt6::MultimediaWidgets
    Qt6::Network
)