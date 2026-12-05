#pragma once

#include "logger.h"
#include "defines.h"

void consoleWrite(const char *message, const LogLevels level);

void consoleOut(const char *message, LogLevels level)
{
    consoleWrite(message, level);
}

void consoleOut(const std::string &message, LogLevels level)
{
    consoleWrite(message.c_str(), level);
}

template <typename T>
void consoleOut(const T &value, LogLevels level)
{
    if constexpr (std::is_arithmetic_v<T>)
        consoleWrite(std::to_string(value).c_str(), level);
    else if constexpr (std::is_same_v<T, const char *>)
        consoleWrite(value, level);
    else
        static_assert(std::is_arithmetic_v<T>, "Unsupported type passed to consoleOut");
}

template <typename... Args>
void TD_ERROR(const Args&... args)
{
    consoleOut("ERROR:", error);
    (consoleOut(args, error), ...);
    consoleOut("\n", error);
}

#if (LOG_WARN_ENABLED == 1)
    template <typename... Args>
    TDAPI void TD_WARN(const Args&... args)
    {
        consoleOut("WARN:", warn);
        (consoleOut(args, warn), ...);
        consoleOut("\n", warn);
    }
#else
    template <typename... Args>
    TDAPI void TD_WARN(const Args &...args)
    {
    // No operation if logging is disabled
    }
#endif

#if (LOG_INFO_ENABLED == 1)
    template <typename... Args>
    TDAPI void TD_INFO(const Args&... args)
    {
        consoleOut("INFO:", info);
        (consoleOut(args, info), ...);
        consoleOut("\n", info);
    }
#else
    template <typename... Args>
    TDAPI void TD_INFO(const Args &...args)
    {
        // No operation if logging is disabled
    }
#endif

#if (LOG_DEBUG_ENABLED == 1)
    template <typename... Args>
    TDAPI void TD_DEBUG(const Args&... args)
    {
        consoleOut("DEBUG:", debug);
        (consoleOut(args, debug), ...);
        consoleOut("\n", debug);
    }
#else
    template <typename... Args>
    TDAPI void TD_DEBUG(const Args &...args)
    {
        // No operation if logging is disabled
    }
#endif