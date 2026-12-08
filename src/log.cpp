// SPDX-FileCopyrightText: 2026 Sultan Luchezarniy and Xeyday contributors <https://github.com/Xeyday>
// SPDX-License-Identifier: MPL-2.0

/**
 * @file
 * @copyright Copyright (c) 2026 Sultan Luchezarniy and Xeyday contributors <https://github.com/Xeyday>
 */
module;

#include <format>
#include <string_view>

module xeyday.diagnostics;

namespace xeyday::logging
{
void logger::log_impl(const log_level level, std::string_view format_string, std::format_args args)
{
    // TODO: logging implementation
}
} // namespace xeyday::logging
