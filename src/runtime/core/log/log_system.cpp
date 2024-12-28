#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/sinks/basic_file_sink.h>

#include "log_system.hpp"

namespace RMEngine
{
    LogSystem::LogSystem()
    {
        auto console_sink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
        console_sink->set_pattern("[%n]%^[%l]%$[%T]%v%");
        console_sink->set_level(spdlog::level::trace);

        auto file_sink = std::make_shared<spdlog::sinks::basic_file_sink_mt>("RMEngine.log", true);
        file_sink->set_pattern("[%n]%^[%l]%$[%T]%v%");
        file_sink->set_level(spdlog::level::trace);

        // TODO：目前只有控制台和文件输出，后续添加Editor控制台的输出
        spdlog::sinks_init_list sink_list = {console_sink, file_sink};

        m_Core_logger = std::make_shared<spdlog::logger>("RMEngine", sink_list);
        m_Core_logger->set_level(spdlog::level::trace);
        m_Core_logger->flush_on(spdlog::level::trace); // 设置最低刷新级别，从而同步

        m_Client_logger = std::make_shared<spdlog::logger>("App", sink_list);
        m_Client_logger->set_level(spdlog::level::trace);

        spdlog::register_logger(m_Core_logger);
        spdlog::register_logger(m_Client_logger);

        m_Core_logger->info("[Log system] initialized");
    }

    LogSystem::~LogSystem()
    {
        m_Core_logger->info("[Log system] shutdown...");
        spdlog::shutdown();
    }
} // namespace RMEngine
