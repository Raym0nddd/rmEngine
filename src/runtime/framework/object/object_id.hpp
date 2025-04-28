#pragma once

#include <cstdint>
#include <limits>
#include <atomic>

namespace RMEngine
{
    using ObjectId = uint32_t;
    constexpr ObjectId INVALID_GOBJECT_ID = std::numeric_limits<uint32_t>::max();

    // TODO: 后续改为全局的guid
    class ObjectIDAllocator
    {
    public:
        static ObjectId alloc();

    private:
        static std::atomic<ObjectId> m_next_id;
    };   
} // namespace RMEngine
