cmake_minimum_required(VERSION 3.16)

project(MantineSurfSearch VERSION 0.1 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets Concurrent)

qt_standard_project_setup()

qt_add_executable(MantineSurfSearch
    main.cpp
    mantinesurfsearch.cpp
    mantinesurfsearch.h
    mantinesurfsearch.ui
    SFMT.c
    calculate.cpp
    calculate.h
)

target_link_libraries(MantineSurfSearch PRIVATE Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Concurrent)

target_compile_definitions(MantineSurfSearch PRIVATE SFMT_MEXP=19937)

set_target_properties(MantineSurfSearch PROPERTIES
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS MantineSurfSearch
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

qt_generate_deploy_app_script(
    TARGET MantineSurfSearch
    OUTPUT_SCRIPT deploy_script
)

install(SCRIPT ${deploy_script})