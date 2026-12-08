// SPDX-FileCopyrightText: 2026 Sultan Luchezarniy and Xeyday contributors <https://github.com/Xeyday>
// SPDX-License-Identifier: MPL-2.0

/**
 * @file
 * @copyright Copyright (c) 2026 Sultan Luchezarniy and Xeyday contributors <https://github.com/Xeyday>
 */
module;

#include "xeyday/xeyday_target_environment.hpp"

module xeyday.diagnostics;

namespace xeyday::debug
{
bool is_debugger_present(const assertion* assertion)
{
    return false;
}

XEYDAY_COLD XEYDAY_NOINLINE
bool process_failure(const assertion* assertion)
{
    return false;
}
} // namespace xeyday::debug
