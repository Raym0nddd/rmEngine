#pragma once

#include "resource/res_objects/objectRes.hpp"
#include "../component/component.hpp"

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

    class GameObject : public std::enable_shared_from_this<GameObject>
    {
    public:
        GameObject(GObjectID id) : m_id(id) {}
        virtual ~GameObject();

        virtual void tick(float deltaTime);

        bool load(const ObjectRes &objectRes);
        void save(const ObjectRes &outObjectRes); // TODO：与Picolo不同，此处需要将组件变更保存到m_res_url定义的JSON文件中

        GObjectID getID() const
        {
            return m_id;
        }

        void setName(std::string newName)
        {
            m_name = newName;
        }
        const std::string getName()
        {
            return m_name;
        }

        bool hasComponent(const std::string& componentName) const;

        std::vector<Component> getComponentsCopy()
        {
            return m_components;
        }

        // TODO:后续补回组件获取相关模板函数
    
    protected:
        GObjectID m_id = INVALID_GOBJECT_ID;
        std::string m_name;
        std::string m_res_url; // 组件定义的文件路径

        // 后续或许改为能反射的Component？
        std::vector<Component> m_components;
    };

} // namespace RMEngine