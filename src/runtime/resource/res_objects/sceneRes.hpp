#pragma once

#include "objectRes.hpp"

namespace RMEngine
{
    class SceneRes
    {
        // 用于physics初始化的相关数据后续再此处加
    public:
        std::vector<ObjectRes> m_objects_res;
    };
} // namespace RMEngine
