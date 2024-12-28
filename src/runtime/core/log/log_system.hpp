#pragma once

#define SPDLOG_ACTIVE_LEVEL SPDLOG_LEVEL_INFO

#include "core/base/singleton_wrapper.hpp"
#include <spdlog/spdlog.h>

namespace RMEngine
{
    class LogSystem final : public Singleton<LogSystem>
    {
    public:
        enum class LogLevel
        {
            fatal,
            error,
            warn,
            info,
            debug
        };

        LogSystem();
        ~LogSystem();

        template <typename... ARGS>
        void log_core(LogLevel level, ARGS &&...args)
        {
            switch (level)
            {
            case LogLevel::error:
                m_Core_logger->error(std::forward<ARGS>(args)...);
                break;
            case LogLevel::warn:
                m_Core_logger->warn(std::forward<ARGS>(args)...);
                break;
            case LogLevel::info:
                m_Core_logger->info(std::forward<ARGS>(args)...);
                break;
            case LogLevel::debug:
                m_Core_logger->debug(std::forward<ARGS>(args)...);
                break;
            }
        }

        template <typename... ARGS>
        void log_client(LogLevel level, ARGS &&...args)
        {
            switch (level)
            {
            case LogLevel::error:
                m_Client_logger->error(std::forward<ARGS>(args)...);
                break;
            case LogLevel::warn:
                m_Client_logger->warn(std::forward<ARGS>(args)...);
                break;
            case LogLevel::info:
                m_Client_logger->info(std::forward<ARGS>(args)...);
                break;
            case LogLevel::debug:
                m_Client_logger->debug(std::forward<ARGS>(args)...);
                break;
            }
        }

    private:
        std::shared_ptr<spdlog::logger> m_Core_logger;
        std::shared_ptr<spdlog::logger> m_Client_logger;
    };
} // namespace RMEngine
