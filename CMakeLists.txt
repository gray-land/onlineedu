cmake_minimum_required(VERSION 3.20)
project(OnlineEduPlatform)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_INCLUDE_CURRENT_DIR ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

set(Qt6_DIR "D:/Qt/6.11.1/mingw_64/lib/cmake/Qt6" CACHE PATH "Qt6 installation directory")

set(MYSQL_DIR "C:/Program Files/MySQL/MySQL Server 8.4" CACHE PATH "MySQL installation directory")

find_package(Qt6 REQUIRED COMPONENTS
    Core
    Gui
    Widgets
    Sql
    Quick
    Svg
    QuickWidgets
    Network
    Multimedia
    MultimediaWidgets
    Concurrent
)

add_subdirectory(module_network)
add_subdirectory(thread_pool)

add_executable(OnlineEduPlatform
    main.cpp
    base_tool/file_util.cpp
    base_tool/msg_encode.cpp
    database/db_manager.cpp
    database/dao_user.cpp
    database/dao_course.cpp
    database/dao_homework.cpp
    database/dao_course_class.cpp
    database/dao_danmu.cpp
    database/dao_operation_log.cpp
    database/dao_record_file.cpp
    database/dao_live_stream.cpp
    database/dao_sensitive_word.cpp
    database/dao_admin.cpp
    module_login/login_verify.cpp
    module_login/login_window.cpp
    module_login/register_dialog.cpp
    module_login/font_awesome.cpp
    module_login/profile_dialog.cpp
    module_course_mgr/course_service.cpp
    module_course_mgr/course_create_dialog.cpp
    module_course_mgr/class_manage_dialog.cpp
    module_main_window/main_window.cpp
    module_main_window/teacher_mainwindow.cpp
    module_main_window/live_stream_dialog.cpp
    module_main_window/teacher_manage_dialog.cpp
    module_homework/homework_submit_dialog.cpp
    module_homework/homework_correct_service.cpp
    module_homework/homework_correct_dialog.cpp
    module_homework/homework_view_dialog.cpp
    module_homework/homework_manager_service.cpp
    module_homework/homework_create_dialog.cpp
    module_homework/homework_manage_dialog.cpp
    module_homework/homework_detail_dialog.cpp
    module_homework/student_homework_overview_dialog.cpp
    module_homework/student_homework_detail_dialog.cpp
    module_interact_qml/interact_dialog.cpp
    module_interact_qml/qml_engine_wrap.cpp
    module_interact_qml/qml_resources.qrc
    res/style/style_resources.qrc
    res/images/image_resources.qrc
    res/icons/icons_resources.qrc
    res/icons/fonts_resources.qrc
    media_stream/audio_video_capture.cpp
    media_stream/stream_recorder.cpp
    media_stream/stream_player.cpp
    media_stream/simple_http_server.cpp
    media_stream/video_compositor.cpp
    module_student_ui/student_mainwindow.cpp
    module_student_ui/student_biz_logic.cpp
    module_student_ui/live_session_dialog.cpp
    module_student_ui/enroll_dialog.cpp
    module_student_ui/replay_dialog.cpp
    module_admin/admin_service.cpp
    module_admin/admin_dialog.cpp
)

target_link_libraries(OnlineEduPlatform PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Sql
    Qt6::Quick
    Qt6::QuickWidgets
    Qt6::Network
    Qt6::Multimedia
    Qt6::MultimediaWidgets
    Qt6::Concurrent
    Qt6::Svg
    network
    thread_pool
)

target_include_directories(OnlineEduPlatform PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/base_tool
    ${CMAKE_CURRENT_SOURCE_DIR}/database
    ${CMAKE_CURRENT_SOURCE_DIR}/module_login
    ${CMAKE_CURRENT_SOURCE_DIR}/module_course_mgr
    ${CMAKE_CURRENT_SOURCE_DIR}/module_main_window
    ${CMAKE_CURRENT_SOURCE_DIR}/module_homework
    ${CMAKE_CURRENT_SOURCE_DIR}/module_interact_qml
    ${CMAKE_CURRENT_SOURCE_DIR}/module_network
    ${CMAKE_CURRENT_SOURCE_DIR}/thread_pool
    ${CMAKE_CURRENT_SOURCE_DIR}/media_stream
    ${CMAKE_CURRENT_SOURCE_DIR}/module_student_ui
    ${CMAKE_CURRENT_SOURCE_DIR}/module_admin
)

if(DEFINED MYSQL_DIR AND NOT MYSQL_DIR STREQUAL "")
    target_include_directories(OnlineEduPlatform PRIVATE
        ${MYSQL_DIR}/include
    )
    target_link_directories(OnlineEduPlatform PRIVATE
        ${MYSQL_DIR}/lib
    )
endif()

if(WIN32)
    set(QT_BIN_DIR "${Qt6_DIR}/../../../bin")
    add_custom_command(TARGET OnlineEduPlatform POST_BUILD
        COMMAND ${QT_BIN_DIR}/windeployqt.exe
                "$<TARGET_FILE:OnlineEduPlatform>"
                --qmldir "${CMAKE_CURRENT_SOURCE_DIR}/module_interact_qml"
                --no-translations
        COMMENT "Running windeployqt to deploy Qt runtime dependencies..."
    )
endif()