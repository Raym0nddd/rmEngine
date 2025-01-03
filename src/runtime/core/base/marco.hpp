#pragma once

#include "singleton_wrapper.hpp"
#include "core/log/log_system.hpp"

// TODO:支持format类型日志
#define LOG_HELPER_CORE(LOG_LEVEL, ...) \
    RMEngine::LogSystem::getInstance().log_core( \
    RMEngine::LogSystem::LogLevel::LOG_LEVEL, \
    "[" + std::string(__FUNCTION__) + "] " + __VA_ARGS__)

#define LOG_HELPER_CLIENT(LOG_LEVEL, ...) \
    RMEngine::LogSystem::getInstance().log_client( \
    RMEngine::LogSystem::LogLevel::LOG_LEVEL, \
    "[" + std::string(__FUNCTION__) + "] " + __VA_ARGS__)

#define LOG_DEBUG_CORE(...) LOG_HELPER_CORE(debug, __VA_ARGS__)
#define LOG_INFO_CORE(...) LOG_HELPER_CORE(info, __VA_ARGS__)
#define LOG_WARN_CORE(...) LOG_HELPER_CORE(warn, __VA_ARGS__)
#define LOG_ERROR_CORE(...) LOG_HELPER_CORE(error, __VA_ARGS__)
#define LOG_FATAL_CORE(...) LOG_HELPER_CORE(fatal, __VA_ARGS__)

#define LOG_DEBUG_CLIENT(...) LOG_HELPER_CLIENT(debug, __VA_ARGS__)
#define LOG_INFO_CLIENT(...) LOG_HELPER_CLIENT(info, __VA_ARGS__)
#define LOG_WARN_CLIENT(...) LOG_HELPER_CLIENT(warn, __VA_ARGS__)
#define LOG_ERROR_CLIENT(...) LOG_HELPER_CLIENT(error, __VA_ARGS__)
#define LOG_FATAL_CLIENT(...) LOG_HELPER_CLIENT(fatal, __VA_ARGS__)
