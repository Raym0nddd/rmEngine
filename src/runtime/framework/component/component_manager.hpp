#pragma once
#include "core/base/singleton_wrapper.hpp"

#include <entt/entt.hpp>
#include <unordered_map>

namespace RMEngine
{
    class ComponentManager : public Singleton<ComponentManager>
    {
    public:
        ComponentManager() = default;
        ~ComponentManager() = default;

        // 注册组件类型
        template <typename T>
        void registerComponentType(const std::string &name)
        {
            // 注册entt（其实注册也没啥用，毕竟用的是自己的数据）
            auto typeInfo = entt::type_id<T>();
            auto factory = entt::meta<T>();
            
            // 使用类型的哈希值作为ID
            auto typeId = entt::type_id<T>();
            m_componentTypeIds.insert_or_assign(name, typeInfo);;
        }

    private:
        entt::meta_ctx m_metaContext;
        std::unordered_map<std::string, entt::type_info> m_componentTypeIds;

    };
} // namespace RMEngine
