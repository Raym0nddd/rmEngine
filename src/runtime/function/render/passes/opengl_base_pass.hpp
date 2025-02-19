#pragma once

#include "opengl_shader.hpp"
#include "opengl_manager.hpp"

namespace RMEngine
{
    // opengl一次基本渲染过程的抽象
    class BasePass
    {
    public:
        friend class OpenglManager;

        // 目前先全部删了，后续有需要再解封
        BasePass() = delete;
        BasePass(const BasePass&) = delete;
        BasePass(BassPass&&) = delete;
        ~BasePass() = default;

        class Builder
        {
            Builder() = default;

            Builder& setVAO(GLuint vao);
        }

    };
} // namespace RMEngine
