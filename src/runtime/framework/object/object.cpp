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

GameObject::~GameObject()
{
    m_components.clear();
}

void GameObject::tick(float deltaTime)
{
    for(auto& component : m_components)
    {
        // FIXME：后面再针对playmode和Editormode进行判断
        component.tick(deltaTime);
    }
}

bool GameObject::hasComponent(const std::string& componentTypeName) const
{
    return true;
    // TODO:等component接入反射系统后，再遍历比较名字
    for(const auto& component : m_components)
    {

    }
}


} // namespace RMEngine
