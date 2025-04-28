#pragma once
#include "core/log/log_level.hpp"

#include <string>

namespace RMEngine
{
    // 基础事件类
    struct Event
    {
        virtual ~Event() = default;
    };

    // 各种事件定义统一在这里
    struct LogEvent final : public Event
    {
        bool isCore = false;
        LogLevel level = LogLevel::Info;
        std::string log;

        LogEvent(LogLevel level, const std::string &log, bool isCore = false)
            : level(level), log(log), isCore(isCore) {}
    };


} // namespace RMEngine
