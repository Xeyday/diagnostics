// SPDX-FileCopyrightText: 2026 Sultan Luchezarniy and Xeyday contributors <https://github.com/Xeyday>
// SPDX-License-Identifier: MPL-2.0

/**
 * @file
 * @copyright Copyright (c) 2026 Sultan Luchezarniy and Xeyday contributors <https://github.com/Xeyday>
 */
module;

#include <source_location>
#include <type_traits>

#include "xeyday/xeyday_debug_break.hpp"

export module xeyday.diagnostics:debug;

import xeyday.fundamentals;
import libassert;

namespace xeyday::debug
{
export struct assertion;

XEYDAY_COLD XEYDAY_NOINLINE bool process_failure(const assertion* assertion);
} // namespace xeyday::debug

export namespace xeyday::debug
{
bool is_debugger_present();

// The same as std::source_location, except that
// it can be constructed with user-defined data.
class source_location
{
public:
    [[nodiscard]]
    constexpr source_location() noexcept = default;
    
    [[nodiscard]]
    explicit source_location(const std::source_location& loc = std::source_location::current())
        : m_line{ loc.line() }, m_column{ loc.column() }, m_file{ loc.file_name() }, m_function{ loc.function_name() } {}
        
    [[nodiscard]]
    source_location(const uint32_t line, const uint32_t column, cpcstr file, cpcstr function)
        : m_line{ line }, m_column{ column }, m_file{ file }, m_function{ function } {}

    [[nodiscard]]
    constexpr auto line() const noexcept
    {
        return m_line;
    }

    [[nodiscard]]
    constexpr auto column() const noexcept
    {
        return m_column;
    }

    [[nodiscard]]
    constexpr auto file_name() const noexcept
    {
        return m_file;
    }

    [[nodiscard]]
    constexpr auto function_name() const noexcept
    {
        return m_function;
    }

private:
    uint32_t m_line{};
    uint32_t m_column{};
    pcstr    m_file{ "" };
    pcstr    m_function{ "" };
};

enum class assertion_severity
{
    trace,
    debug,
    notice,  // safe to skip, backlog
    warning, // not recommended
    error,   // not normal, engine still can survive though
    critical // can't handle
};

#ifdef NDEBUG
inline constexpr auto s_assertion_level = assertion_severity::error;
#else
inline constexpr auto s_assertion_level = assertion_severity::trace;
#endif

struct [[maybe_unused]] assertion
{
    const bool pass;
    cpcstr reason{};
    const assertion_severity level{ assertion_severity::error };

    const source_location loc{ std::source_location::current() };

    struct completion
    {
    private:
        friend struct assertion;

        completion() = default;
        completion(const completion&) = delete;
        completion(completion&&) = default;
    };

    completion result
    {
        (XEYDAY_UNLIKELY(!pass) && level >= s_assertion_level && process_failure(this)
            ? XEYDAY_DEBUG_BREAK
            : void{}, completion{})
    };

    [[nodiscard]]
    explicit operator bool() const
    {
        return XEYDAY_LIKELY(pass);
    }
};

static_assert(std::is_aggregate_v<assertion>,
    "To insert the breakpoint at the call site, "
    "the assertion struct must be an aggregate.");

// Mark a code path as unreachable, invoking a debug report.
// In debug builds, it is possible to continue execution.
// In release builds, this will invoke undefined behavior.
#ifdef NDEBUG
[[noreturn]] XEYDAY_NOINLINE XEYDAY_COLD
#else
// Try to force the debugger to land in the calling code upon hitting
XEYDAY_FORCE_INLINE XEYDAY_NODEBUG
#endif
void unreachable(const char* description = nullptr) noexcept
{
    // TODO: call debug report here
    (void)description;
#ifdef NDEBUG
#   ifdef XEYDAY_UNREACHABLE
    XEYDAY_UNREACHABLE;
#   else
    XEYDAY_DEBUG_TRAP;
#   endif
#endif
}
} // namespace xeyday::debug

export namespace xeyday
{
using debug::assertion_severity;
using debug::assertion;
} // export namespace xeyday
