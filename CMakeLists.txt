cmake_minimum_required(VERSION 3.16)
project(pressoff VERSION 0.1.0 LANGUAGES C)

# SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
# SPDX-License-Identifier: GPL-3.0-only

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(CMAKE_POSITION_INDEPENDENT_CODE ON)

option(PRESSOFF_BUILD_TESTS "Build unit tests" ON)
option(PRESSOFF_BUILD_SHARED "Build shared library" ON)
option(PRESSOFF_BUILD_STATIC "Build static library" ON)

include(GNUInstallDirs)

set(PRESSOFF_SOURCES
    src/lexer.c
    src/parser.c
    src/formatter.c
    src/macro.c
    src/preproc.c
    src/output.c
    src/output_ditroff.c
    src/context.c
    src/document.c
)

set(PRESSOFF_HEADERS
    include/pressoff/pressoff.h
    include/pressoff/lexer.h
    include/pressoff/parser.h
    include/pressoff/formatter.h
    include/pressoff/macro.h
    include/pressoff/preproc.h
    include/pressoff/output.h
    include/pressoff/context.h
    include/pressoff/document.h
)

if(PRESSOFF_BUILD_STATIC)
    add_library(pressoff_static STATIC ${PRESSOFF_SOURCES})
    target_include_directories(pressoff_static
        PUBLIC
            $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
            $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
    )
    set_target_properties(pressoff_static PROPERTIES OUTPUT_NAME pressoff)
endif()

if(PRESSOFF_BUILD_SHARED)
    add_library(pressoff_shared SHARED ${PRESSOFF_SOURCES})
    target_include_directories(pressoff_shared
        PUBLIC
            $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
            $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
    )
    set_target_properties(pressoff_shared PROPERTIES
        OUTPUT_NAME pressoff
        VERSION ${PROJECT_VERSION}
        SOVERSION ${PROJECT_VERSION_MAJOR}
    )
endif()

if(PRESSOFF_BUILD_STATIC AND PRESSOFF_BUILD_SHARED)
    add_library(pressoff INTERFACE)
    target_link_libraries(pressoff INTERFACE pressoff_static)
    target_include_directories(pressoff
        INTERFACE
            $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
            $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
    )
elseif(PRESSOFF_BUILD_STATIC)
    add_library(pressoff ALIAS pressoff_static)
elseif(PRESSOFF_BUILD_SHARED)
    add_library(pressoff ALIAS pressoff_shared)
endif()

add_library(pressoff::pressoff ALIAS pressoff)

install(TARGETS pressoff_static pressoff_shared pressoff
    EXPORT pressoffTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(FILES ${PRESSOFF_HEADERS}
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/pressoff
)

install(EXPORT pressoffTargets
    FILE pressoffTargets.cmake
    NAMESPACE pressoff::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/pressoff
)

include(CMakePackageConfigHelpers)
configure_package_config_file(
    cmake/pressoffConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/pressoffConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/pressoff
)
write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/pressoffConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)
install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/pressoffConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/pressoffConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/pressoff
)

configure_file(
    cmake/pressoff.pc.in
    ${CMAKE_CURRENT_BINARY_DIR}/pressoff.pc
    @ONLY
)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/pressoff.pc
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig
)

if(PRESSOFF_BUILD_TESTS)
    enable_testing()

    include(FetchContent)
    FetchContent_Declare(
        unity
        GIT_REPOSITORY https://github.com/ThrowTheSwitch/Unity.git
        GIT_TAG v2.6.0
    )
    FetchContent_MakeAvailable(unity)

    set(TEST_SOURCES
        tests/test_lexer.c
        tests/test_parser.c
        tests/test_formatter.c
        tests/test_macro_ms.c
        tests/test_macro_man.c
        tests/test_macro_mm.c
        tests/test_preproc_tbl.c
        tests/test_preproc_eqn.c
        tests/test_preproc_pic.c
        tests/test_output_ascii.c
        tests/test_output_ditroff.c
        tests/test_main.c
    )

    add_executable(pressoff_tests ${TEST_SOURCES})
    target_link_libraries(pressoff_tests PRIVATE pressoff_static unity)
    target_include_directories(pressoff_tests PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
    )

    foreach(test_source ${TEST_SOURCES})
        get_filename_component(test_name ${test_source} NAME_WE)
        add_test(NAME ${test_name} COMMAND pressoff_tests ${test_name})
    endforeach()
endif()
