#include "console_panel.hpp"
#include "imgui.h"

#include "function/debug/debug_system.hpp"

namespace RMEngine
{
    void ConsolePanel::init()
    {
        // 订阅日志事件
        logEventHandlerId = EventSystem::getInstance().subscribe<LogEvent>([this](const LogEvent &event)
                                                                           { addLog(event.level, event.log.c_str()); });
    }

    void ConsolePanel::tick(float deltaTime)
    {
        // TODO：目前先使用官方的，有时间再进行Icon加入和其它feature
        ImGui::Begin("Console");

        // Options menu
        if (ImGui::BeginPopup("Options"))
        {
            ImGui::Checkbox("Auto-scroll", &m_autoScroll);
            ImGui::EndPopup();
        }

        // Main window
        if (ImGui::Button("Options"))
            ImGui::OpenPopup("Options");
        ImGui::SameLine();
        bool clear = ImGui::Button("Clear");
        ImGui::SameLine();
        bool copy = ImGui::Button("Copy");
        ImGui::SameLine();
        m_filter.Draw("Filter", -100.0f);

        ImGui::Separator();

        if (ImGui::BeginChild("scrolling", ImVec2(0, 0), ImGuiChildFlags_None, ImGuiWindowFlags_HorizontalScrollbar))
        {
            if (clear)
                clearLog();
            if (copy)
                ImGui::LogToClipboard();

            ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0, 2));
            const char *buf = m_logBuffer.begin();
            const char *buf_end = m_logBuffer.end();
            if (m_filter.IsActive())
            {
                // In this example we don't use the clipper when Filter is enabled.
                // This is because we don't have random access to the result of our filter.
                // A real application processing logs with ten of thousands of entries may want to store the result of
                // search/filter.. especially if the filtering function is not trivial (e.g. reg-exp).
                for (int line_no = 0; line_no < m_lineOffsets.size(); line_no++)
                {
                    const char *buf = m_logBuffer.begin();
                    const char *buf_end = m_logBuffer.end();
                    const char *line_start = buf + m_lineOffsets[line_no];
                    const char *line_end = (line_no + 1 < m_lineOffsets.size()) ? (buf + m_lineOffsets[line_no + 1] - 1) : buf_end;

                    if (m_filter.PassFilter(line_start, line_end))
                        printALog(line_start, line_end, line_no);
                }
            }
            else
            {
                // The simplest and easy way to display the entire buffer:
                //   ImGui::TextUnformatted(buf_begin, buf_end);
                // And it'll just work. TextUnformatted() has specialization for large blob of text and will fast-forward
                // to skip non-visible lines. Here we instead demonstrate using the clipper to only process lines that are
                // within the visible area.
                // If you have tens of thousands of items and their processing cost is non-negligible, coarse clipping them
                // on your side is recommended. Using ImGuiListClipper requires
                // - A) random access into your data
                // - B) items all being the  same height,
                // both of which we can handle since we have an array pointing to the beginning of each line of text.
                // When using the filter (in the block of code above) we don't have random access into the data to display
                // anymore, which is why we don't use the clipper. Storing or skimming through the search result would make
                // it possible (and would be recommended if you want to search through tens of thousands of entries).
                ImGuiListClipper clipper;
                clipper.Begin(m_lineOffsets.size());
                while (clipper.Step())
                {
                    for (int line_no = clipper.DisplayStart; line_no < clipper.DisplayEnd; line_no++)
                    {
                        const char *buf = m_logBuffer.begin();
                        const char *buf_end = m_logBuffer.end();
                        const char *line_start = buf + m_lineOffsets[line_no];
                        const char *line_end = (line_no + 1 < m_lineOffsets.size()) ? (buf + m_lineOffsets[line_no + 1] - 1) : buf_end;
                        printALog(line_start, line_end, line_no);
                    }
                }
                clipper.End();
            }
            ImGui::PopStyleVar();

            // Keep up at the bottom of the scroll region if we were already at the bottom at the beginning of the frame.
            // Using a scrollbar or mouse-wheel will take away from the bottom edge.
            if (m_autoScroll && ImGui::GetScrollY() >= ImGui::GetScrollMaxY())
                ImGui::SetScrollHereY(1.0f);
        }
        ImGui::EndChild();
        ImGui::End();
    }

    void ConsolePanel::clear()
    {
        // 取消订阅日志事件
        EventSystem::getInstance().unsubscribe<LogEvent>(logEventHandlerId);
    }

    void ConsolePanel::printALog(const char *lineStart, const char *lineEnd, const uint32_t lineNo)
    {
        // LOG_DEBUG_CORE("Print Log Line No.{}", lineNo);

        ImU32 color = LogLevelColors[static_cast<int>(m_logLevels[lineNo])];
        ImGui::TextColored(
            ImGui::ColorConvertU32ToFloat4(color),
            fmt::format("{:<8}",
                        LogLevelStrs[static_cast<int>(m_logLevels[lineNo])])
                .c_str());

        ImGui::SameLine();
        ImGui::TextUnformatted(lineStart, lineEnd);
    }

    template <typename... Args>
    void ConsolePanel::addLog(LogLevel level, const char *fmt, Args &&...args)
    {
        // 使用 fmt 库格式化日志内容
        std::string formatted = fmt::format(fmt, std::forward<Args>(args)...);
        int oldBufferSize = m_logBuffer.size();
        m_logBuffer.append(formatted.c_str());

        // 更新级别缓存和行偏移量
        m_logLevels.push_back(level);
        m_lineOffsets.push_back(oldBufferSize);
    }

    void ConsolePanel::clearLog()
    {
        // 清空日志
        m_logBuffer.clear();
        m_logLevels.clear();
        m_lineOffsets.clear();
    }
} // namespace RMEngine
