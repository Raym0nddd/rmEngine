#pragma once

#include "singleton_wrapper.hpp"
#include "core/log/log_system.hpp"

#include <iostream>
#include <fmt/core.h>
#include <string_view>

// TODO:支持format类型日志
#define LOG_HELPER_CORE(LOG_LEVEL, ...) \
    RMEngine::LogSystem::getInstance().log_core( \
    RMEngine::LogSystem::LogLevel::LOG_LEVEL, \
    "[" + std::string(__FUNCTION__) + "] " + __VA_ARGS__)

#define LOG_HELPER_CLIENT(LOG_LEVEL, ...) \
    RMEngine::LogSystem::getInstance().log_client( \
    RMEngine::LogSystem::LogLevel::LOG_LEVEL, \
    "[" + std::string(__FUNCTION__) + "] " + __VA_ARGS__)

#define LOG_DEBUG_CORE(...) LOG_HELPER_CORE(Debug, __VA_ARGS__)
#define LOG_INFO_CORE(...) LOG_HELPER_CORE(Info, __VA_ARGS__)
#define LOG_WARN_CORE(...) LOG_HELPER_CORE(Warn, __VA_ARGS__)
#define LOG_ERROR_CORE(...) LOG_HELPER_CORE(Error, __VA_ARGS__)
#define LOG_FATAL_CORE(...) LOG_HELPER_CORE(Fatal, __VA_ARGS__)

#define LOG_DEBUG_CLIENT(...) LOG_HELPER_CLIENT(Debug, __VA_ARGS__)
#define LOG_INFO_CLIENT(...) LOG_HELPER_CLIENT(Info, __VA_ARGS__)
#define LOG_WARN_CLIENT(...) LOG_HELPER_CLIENT(Warn, __VA_ARGS__)
#define LOG_ERROR_CLIENT(...) LOG_HELPER_CLIENT(Error, __VA_ARGS__)
#define LOG_FATAL_CLIENT(...) LOG_HELPER_CLIENT(Fatal, __VA_ARGS__)

// 自定义断言
template<typename... Args>
void CustomAssert(bool condition, std::string_view message, Args... args)
{
    if (!condition)
    {
        std::cerr << "Assertion Failed: " << fmt::format(message, args...) << std::endl;
        exit(1);
    }
}

#ifdef NO_DEBUG
#define RM_ASSERT(...)
#else
#define RM_ASSERT(...) CustomAssert(__VA_ARGS__)
#endif
