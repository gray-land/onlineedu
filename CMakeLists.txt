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
    Widgets
    Sql
<<<<<<< HEAD
    Quick
    QuickWidgets
    Network
=======
    Core
    Network
    Test
    QuickWidgets
>>>>>>> 7f11d6e (学生端除查看录播功能已基本完善，后续缺少功能再补足)
)

add_subdirectory(module_network)

add_executable(OnlineEduPlatform
    main.cpp
    base_tool/file_util.cpp
    base_tool/msg_encode.cpp
    database/db_manager.cpp
    database/dao_user.cpp
    database/dao_course.cpp
    database/dao_homework.cpp
    database/dao_danmu.cpp
    module_login/login_verify.cpp
    module_login/login_window.cpp
    module_course_mgr/course_service.cpp
    module_course_mgr/course_create_dialog.cpp
    module_main_window/main_window.cpp
    module_homework/homework_submit_dialog.cpp
    module_homework/homework_correct_service.cpp
    module_homework/homework_correct_dialog.cpp
    module_homework/homework_view_dialog.cpp
    module_interact_qml/interact_dialog.cpp
    module_interact_qml/qml_engine_wrap.cpp
    module_interact_qml/qml_resources.qrc
    module_student_ui/student_mainwindow.cpp
    module_student_ui/student_biz_logic.cpp
    module_student_ui/live_session_dialog.cpp
)

target_link_libraries(OnlineEduPlatform PRIVATE
    Qt6::Widgets
    Qt6::Sql
    Qt6::Quick
    Qt6::QuickWidgets
    Qt6::Network
    network
)

target_include_directories(OnlineEduPlatform PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/base_tool
    ${CMAKE_CURRENT_SOURCE_DIR}/database
    ${CMAKE_CURRENT_SOURCE_DIR}/module_login
    ${CMAKE_CURRENT_SOURCE_DIR}/module_course_mgr
    ${CMAKE_CURRENT_SOURCE_DIR}/module_main_window
    ${CMAKE_CURRENT_SOURCE_DIR}/module_homework
    ${CMAKE_CURRENT_SOURCE_DIR}/module_interact_qml
    ${CMAKE_CURRENT_SOURCE_DIR}/module_student_ui
)

# Windows部署: 使用windeployqt自动部署Qt运行时依赖
if(WIN32)
    set(QT_BIN_DIR "${Qt6_DIR}/../../../bin")
    add_custom_command(TARGET OnlineEduPlatform POST_BUILD
        COMMAND ${QT_BIN_DIR}/windeployqt.exe
                \"$<TARGET_FILE:OnlineEduPlatform>\"
                --qmldir "${CMAKE_CURRENT_SOURCE_DIR}/module_interact_qml"
                --no-translations
        COMMENT "Running windeployqt to deploy Qt runtime dependencies..."
    )
endif()
