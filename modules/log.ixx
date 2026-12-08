// SPDX-FileCopyrightText: 2026 Sultan Luchezarniy and Xeyday contributors <https://github.com/Xeyday>
// SPDX-License-Identifier: MPL-2.0

/**
 * @file
 * @copyright Copyright (c) 2026 Sultan Luchezarniy and Xeyday contributors <https://github.com/Xeyday>
 */
module;

#include <format>
#include <string_view>
#include <utility>

#include "fixed_string.hpp"

#include "xeyday/xeyday_target_environment.hpp"

export module xeyday.diagnostics:log;

import xeyday.fundamentals;

export namespace xeyday::logging
{
enum class log_level : uint8_t
{
    trace,
    debug,
    verbose,

    notice,
    warning,
    error,

    critical,

    disabled,
};

#ifdef NDEBUG
inline constexpr auto LOG_LEVEL = log_level::warning;
#else
inline constexpr auto LOG_LEVEL = log_level::trace;
#endif

class logger
{
    pcstr                       m_name;
    log_level                   m_level;

    void            log_impl    ( log_level level, std::string_view format_string, std::format_args args );

public:
    explicit        logger      ( cpcstr name, const log_level level = LOG_LEVEL ) : m_name( name ), m_level( level ) { }

    template                    < typename... Args >
    constexpr void  log         ( const log_level level, std::format_string<Args...> format_string, Args&&... args )
    {
        if ( level < m_level )
            return;

        if ( std::is_constant_evaluated() )
        {
            // TODO: format at compile time, so that log_impl receives simple "string".
        }

        log_impl( level, format_string.get(), std::make_format_args( args... ) );
    }

    void            set_level   ( log_level level )
    {
        m_level = level;
    }
};

// Only exists because:
// 1. I like how vertically symmetrical the colons are:
//    log::info(...) instead of log.info(...)
// 2. It makes it clear that we're dealing with a global object,
//    while pointer syntax doesn't and isn't as pretty.
template < fixstr::fixed_string LoggerName, log_level Level = LOG_LEVEL >
class namespace_logger
{
    inline static logger        m_logger{ LoggerName.c_str(), Level };

public:
    namespace_logger            ( ) = delete;
    namespace_logger            ( namespace_logger&  ) = delete;
    namespace_logger            ( namespace_logger&& ) = delete;
    namespace_logger& operator= ( namespace_logger&  ) = delete;
    namespace_logger& operator= ( namespace_logger&& ) = delete;

public:
    template                    < typename... Args >
    XEYDAY_FORCE_INLINE
    static
    constexpr void  log         ( const log_level level, pcstr format_string, Args&&... args )
    {
        m_logger.log            ( level, format_string, std::forward<Args>(args)... );
    }

    template                    < typename... Args >
    XEYDAY_FORCE_INLINE
    static
    constexpr void  trace       ( pcstr format_string, Args&&... args )
    {
        m_logger.log            ( log_level::trace,     format_string, std::forward<Args>(args)... );
    }

    template                    < typename... Args >
    XEYDAY_FORCE_INLINE
    static
    constexpr void  debug       ( pcstr format_string, Args&&... args )
    {
        m_logger.log            ( log_level::debug,     format_string, std::forward<Args>(args)... );
    }

    template                    < typename... Args >
    XEYDAY_FORCE_INLINE
    static
    constexpr void  info        ( pcstr format_string, Args&&... args )
    {
        m_logger.log            ( log_level::verbose,   format_string, std::forward<Args>(args)... );
    }

    template                    < typename... Args >
    XEYDAY_FORCE_INLINE
    static
    constexpr void  notice      ( pcstr format_string, Args&&... args )
    {
        m_logger.log            ( log_level::notice,    format_string, std::forward<Args>(args)... );
    }

    template                    < typename... Args >
    XEYDAY_FORCE_INLINE
    static
    constexpr void  warning     ( pcstr format_string, Args&&... args )
    {
        m_logger.log            ( log_level::warning,   format_string, std::forward<Args>(args)... );
    }

    template                    < typename... Args >
    XEYDAY_FORCE_INLINE
    static
    constexpr void  error       ( pcstr format_string, Args&&... args )
    {
        m_logger.log            ( log_level::error,     format_string, std::forward<Args>(args)... );
    }

    template                    < typename... Args >
    XEYDAY_FORCE_INLINE
    static
    constexpr void  critical    ( pcstr format_string, Args&&... args )
    {
        m_logger.log            ( log_level::critical,  format_string, std::forward<Args>(args)... );
    }
};
} // export namespace xeyday::logging

export namespace xeyday
{
using logging::log_level;

// Global logger
using log = logging::namespace_logger<"xeyday">;
} // export namespace xeyday
