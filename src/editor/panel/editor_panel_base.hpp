#pragma once

namespace RMEngine
{
    class PanelBase
    {
    public:
        PanelBase() = default;
        virtual ~PanelBase() = default;

        virtual void init() = 0;
        virtual void tick(float deltaTime) = 0;
        virtual void clear() = 0;
    };
} // namespace RMEngine