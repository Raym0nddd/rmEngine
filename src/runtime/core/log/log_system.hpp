#pragma once

#define SPDLOG_ACTIVE_LEVEL SPDLOG_LEVEL_INFO
#include "log_level.hpp"
#include "core/event/event_system.hpp"
#include "core/base/singleton_wrapper.hpp"
#include "core/base/ptr_macro.hpp"

#include <spdlog/spdlog.h>

namespace RMEngine
{
    class LogSystem final : public Singleton<LogSystem>
    {
    public:
        LogSystem();
        ~LogSystem();

        template <typename... ARGS>
        void log_core(LogLevel level, ARGS &&...args)
        {
            switch (level)
            {
            case LogLevel::Error:
                m_Core_logger->error(std::forward<ARGS>(args)...);
                break;
            case LogLevel::Warn:
                m_Core_logger->warn(std::forward<ARGS>(args)...);
                break;
            case LogLevel::Info:
                m_Core_logger->info(std::forward<ARGS>(args)...);
                break;
            case LogLevel::Debug:
                m_Core_logger->debug(std::forward<ARGS>(args)...);
                break;
            }

            // 触发日志事件
            LogEvent event(level, fmt::format(std::forward<ARGS>(args)...), true);
            EventSystem::getInstance().invoke(event);
        }

        template <typename... ARGS>
        void log_client(LogLevel level, ARGS &&...args)
        {
            switch (level)
            {
            case LogLevel::Error:
                m_Client_logger->error(std::forward<ARGS>(args)...);
                break;
            case LogLevel::Warn:
                m_Client_logger->warn(std::forward<ARGS>(args)...);
                break;
            case LogLevel::Info:
                m_Client_logger->info(std::forward<ARGS>(args)...);
                break;
            case LogLevel::Debug:
                m_Client_logger->debug(std::forward<ARGS>(args)...);
                break;
            }

            // 触发日志事件
            LogEvent event(level, fmt::format(std::forward<ARGS>(args)...), false);
            EventSystem::getInstance().invoke(event);
        }

    private:
        Ptr<spdlog::logger> m_Core_logger;
        Ptr<spdlog::logger> m_Client_logger;
    };
} // namespace RMEngine
