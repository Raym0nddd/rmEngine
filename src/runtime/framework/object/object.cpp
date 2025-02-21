#include "object.hpp"
#include "core/base/marco.hpp"

namespace RMEngine
{
#pragma region GameObject ID Allocator相关
std::atomic<GObjectID> GObjectIDAllocator::m_next_id = 0;

GObjectID GObjectIDAllocator::alloc()
{
    GObjectID new_object_id = m_next_id.load();
    m_next_id.fetch_add(1);
    if(new_object_id >= INVALID_GOBJECT_ID)
    {
        LOG_ERROR_CORE("GameObjectId超过引擎上限！");
    }
    return new_object_id;
}
#pragma endregion


} // namespace RMEngine
