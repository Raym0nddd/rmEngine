#pragma once

#include <string>
#include <vector>

namespace RMEngine
{
    class WorldRes
    {
    public:
        // world name
        std::string m_name;

        // 包含的所有scene的加载路径
        std::vector<std::string> m_scene_urls;

        // 默认的active scene的加载路径
        std::string m_default_scene_url;
    };
} // namespace RMEngine
