cmake_minimum_required(VERSION 3.19)
project(WoodballScoresheet LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(WoodballScoresheet
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp mainwindow.h mainwindow.ui
    scoresheetwindow.h scoresheetwindow.cpp scoresheetwindow.ui
    riwayatwindow.h riwayatwindow.cpp riwayatwindow.ui
    backend.cpp backend.h
)

target_link_libraries(WoodballScoresheet
    PRIVATE
        Qt::Core
        Qt::Widgets
)

install(TARGETS WoodballScoresheet
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET WoodballScoresheet
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
