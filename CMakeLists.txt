# SPDX-FileCopyrightText: 2026 Sultan Luchezarniy and Xeyday contributors <https://github.com/Xeyday>
# SPDX-License-Identifier: MPL-2.0

cmake_minimum_required(VERSION 4.2)

project(Xeyday.Diagnostics
    DESCRIPTION "Debugging and logging facility for Xeyday"
    HOMEPAGE_URL "https://github.com/Xeyday/diagnostics"
    LANGUAGES CXX
)

set(XEYDAY_DIAGNOSTICS_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}")
set(XEYDAY_DIAGNOSTICS_SOURCES_DIR "${CMAKE_CURRENT_SOURCE_DIR}/src")
set(XEYDAY_DIAGNOSTICS_INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/include")

option(XEYDAY_DIAGNOSTICS_BUILD_TESTS "Build Xeyday.Diagnostics tests" ${PROJECT_IS_TOP_LEVEL})

add_subdirectory(dependencies/xeyday/fundamentals)
xeyday_require_cxx20()

add_subdirectory(dependencies)
add_subdirectory(src)

if (XEYDAY_DIAGNOSTICS_BUILD_TESTS)
    enable_testing()
    add_subdirectory(testing)
endif()
