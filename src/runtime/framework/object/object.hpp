#pragma once

#include "resource/res_objects/objectRes.hpp"
#include "../component/component.hpp"

#include <entt/entt.hpp>
#include <string>
#include <atomic>
#include <limits>
#include <memory>

namespace RMEngine
{
#pragma region GameObject ID Allocator相关
    using GObjectID = std::size_t;
    constexpr GObjectID INVALID_GOBJECT_ID = std::numeric_limits<std::size_t>::max();

    class GObjectIDAllocator
    {
    public:
        static GObjectID alloc();

    private:
        static std::atomic<GObjectID> m_next_id;
    };
#pragma endregion

    class GameObject
    {
    public:
    
    protected:

        
    };

} // namespace RMEngine