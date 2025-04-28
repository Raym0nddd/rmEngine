#pragma once
#include <cstdint>

namespace RMEngine
{
    class Engine
    {
    public:
        Engine() = default;
        ~Engine() = default;

        void init(uint32_t, uint32_t);
        void tick(float deltaTime);
        
        // void shutdown();
        // void clear();
    };
} // namespace RMEngine