#pragma once
#include "function/window/window_system.hpp"

#include <filesystem>
#include <commdlg.h>

namespace RMEngine
{
    // TODO: 自动导向默认的Asset路径，自动添加文件后缀名
    // 单文件平台文件保存打开逻辑，目前只支持Windows平台
    std::filesystem::path openFileDialog(const char *filter = "All Files\0*.*\0")
    {
        OPENFILENAMEW ofn;         // 注意使用W后缀的结构体
        wchar_t szFile[260] = {0}; // 使用宽字符数组

        // 将ANSI字符串转换为宽字符
        wchar_t wFilter[260] = {0};
        MultiByteToWideChar(CP_UTF8, 0, filter, -1, wFilter, 260);

        // 初始化 OPENFILENAMEW
        ZeroMemory(&ofn, sizeof(ofn));
        ofn.lStructSize = sizeof(ofn);
        ofn.hwndOwner = WindowSystem::getInstance().getWindowNativeHandle();
        ofn.lpstrFile = szFile;
        ofn.nMaxFile = sizeof(szFile) / sizeof(wchar_t);
        ofn.lpstrFilter = wFilter; // 使用转换后的宽字符
        ofn.nFilterIndex = 1;
        ofn.lpstrFileTitle = nullptr;
        ofn.nMaxFileTitle = 0;
        ofn.lpstrInitialDir = nullptr;
        ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;

        // 显示打开对话框
        if (GetOpenFileNameW(&ofn) == TRUE)
            return std::filesystem::path(ofn.lpstrFile);

        return std::filesystem::path();
    }

    std::filesystem::path saveFileDialog(const char *filter = "All Files\0*.*\0")
    {
        OPENFILENAMEW ofn;
        wchar_t szFile[260] = {0};
    
        // 将ANSI字符串转换为宽字符
        wchar_t wFilter[260] = {0};
        MultiByteToWideChar(CP_UTF8, 0, filter, -1, wFilter, 260);
    
        // 初始化 OPENFILENAMEW
        ZeroMemory(&ofn, sizeof(ofn));
        ofn.lStructSize = sizeof(ofn);
        ofn.hwndOwner = WindowSystem::getInstance().getWindowNativeHandle();
        ofn.lpstrFile = szFile;
        ofn.nMaxFile = sizeof(szFile) / sizeof(wchar_t);
        ofn.lpstrFilter = wFilter;
        ofn.nFilterIndex = 1;
        ofn.lpstrFileTitle = nullptr;
        ofn.nMaxFileTitle = 0;
        ofn.lpstrInitialDir = nullptr;
        ofn.Flags = OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST;
    
        // 显示保存对话框
        if (GetSaveFileNameW(&ofn) == TRUE)  // 注意使用W后缀的API
            return std::filesystem::path(ofn.lpstrFile);
    
        return std::filesystem::path();
    }

} // namespace RMEngine
