#pragma once
#include <string>
#include "defines.h"


// Comment the line specific to the logging level you want to disable
#define LOG_WARN_ENABLED    1
#define LOG_INFO_ENABLED    1
#define LOG_DEBUG_ENABLED   1
#define LOG_TRACE_ENABLED   1

// Disable debug and trace logging for release builds
#if TDRELEASE
    #define LOG_DEBUG_ENABLED   0
    #define LOG_TRACE_ENABLED   0
#endif

enum LogLevels : u8
{
    fatal,
    error,
    warn,
    info,
    debug,
    trace,
};

template <typename... Args>
TDAPI void TD_ERROR(const Args&... args);

template <typename... Args>
TDAPI void TD_WARN(const Args&... args);

template <typename... Args>
TDAPI void TD_INFO(const Args&... args);

template <typename... Args>
TDAPI void TD_DEBUG(const Args&... args);

#include "logger.inl"