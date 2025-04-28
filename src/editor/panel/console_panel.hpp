#pragma once
#include "editor_panel_base.hpp"
#include "core/log/log_system.hpp"
#include "core/event/event_system.hpp"

#include "imgui.h"

namespace RMEngine
{
    class ConsolePanel : public PanelBase
    {
    public:
        ConsolePanel() = default;
        ~ConsolePanel() = default;

        void init() override;
        void tick(float deltaTime) override;
        void clear() override;

        void printALog(const char*, const char*, const uint32_t);
        void ImGuiTest();

        template <typename... Args>
        void addLog(LogLevel level, const char *fmt, Args &&...args);
        void clearLog();

    private:
        static constexpr const char *LogLevelStrs[] = {
            "[FATAL]",
            "[ERROR]",
            "[WARN]",
            "[INFO]",
            "[DEBUG]",
            "[UNKNOWN]",
        };
        static constexpr ImU32 LogLevelColors[] = {
            IM_COL32(139, 0, 0, 255),       // FATAL
            IM_COL32(255, 0, 0, 255),       // ERROR
            IM_COL32(255, 255, 0, 255),     // WARN
            IM_COL32(255, 255, 255, 255),   // INFO
            IM_COL32(173, 216, 230, 255),   // DEBUG
            IM_COL32(128, 0, 128, 255),     // UNKNOWN
        };


        bool m_autoScroll = true;          // 自动滚动
        ImGuiTextBuffer m_logBuffer;       // 日志缓冲区
        std::vector<int> m_lineOffsets;    // 日志行偏移量
        std::vector<LogLevel> m_logLevels; // 日志级别

        ImGuiTextFilter m_filter;       // 日志过滤器
        ImGuiTextBuffer m_searchBuffer; // 搜索缓冲区

        HandlerId logEventHandlerId;    // 日志事件处理器ID
    };
} // namespace RMEngine
