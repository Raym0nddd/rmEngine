#pragma once

#define SPDLOG_ACTIVE_LEVEL SPDLOG_LEVEL_INFO

#include "core/base/singleton_wrapper.hpp"
#include "core/base/ptr_macro.hpp"

#include <spdlog/spdlog.h>

namespace RMEngine
{
    class LogSystem final : public Singleton<LogSystem>
    {
    public:
        enum class LogLevel
        {
            Fatal,
            Error,
            Warn,
            Info,
            Debug
        };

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
        }

    private:
        Ptr<spdlog::logger> m_Core_logger;
        Ptr<spdlog::logger> m_Client_logger;
    };
} // namespace RMEngine
