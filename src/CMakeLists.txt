# SPDX-FileCopyrightText: 2026 Sultan Luchezarniy and Xeyday contributors <https://github.com/Xeyday>
# SPDX-License-Identifier: MPL-2.0

add_library(xeyday.diagnostics STATIC)

target_sources_grouped(xeyday.diagnostics
    PUBLIC
    FILE_SET HEADERS
    BASE_DIRS "${XEYDAY_DIAGNOSTICS_INCLUDE_DIR}"
    SOURCE_GROUP "Headers"
    FILES
    "${XEYDAY_DIAGNOSTICS_INCLUDE_DIR}/xeyday/diagnostics/assertions.hpp"

    PUBLIC
    FILE_SET CXX_MODULES
    BASE_DIRS "${XEYDAY_DIAGNOSTICS_SOURCE_DIR}/modules"
    SOURCE_GROUP "Modules"
    FILES
    "${XEYDAY_DIAGNOSTICS_SOURCE_DIR}/modules/debug.ixx"
    "${XEYDAY_DIAGNOSTICS_SOURCE_DIR}/modules/diagnostics.ixx"
    "${XEYDAY_DIAGNOSTICS_SOURCE_DIR}/modules/log.ixx"

    PRIVATE
    SOURCE_GROUP "Kernel"
    "debug.cpp"
    "log.cpp"
)

target_include_directories(xeyday.diagnostics
    PUBLIC
    "${XEYDAY_DIAGNOSTICS_INCLUDE_DIR}"
)

target_compile_definitions(xeyday.diagnostics
    PUBLIC
    XEYDAY_DIAGNOSTICS_STATIC_BUILD
    LIBASSERT_PREFIX_ASSERTIONS
    PRIVATE
    XEYDAY_DIAGNOSTICS_EXPORTS
)

target_link_libraries(xeyday.diagnostics
    PUBLIC
    xeyday::fundamentals
    fixed_string::fixed_string
    libassert::assert
)
