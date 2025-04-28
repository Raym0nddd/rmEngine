#pragma once
#include "event.hpp"
#include "core/base/singleton_wrapper.hpp"

#include <unordered_map>
#include <typeindex>
#include <atomic>
#include <functional>
#include <vector>

namespace RMEngine
{
    using HandlerId = std::size_t;
    class EventSystem : public Singleton<EventSystem>
    {
    public:
        EventSystem() = default;
        ~EventSystem() = default;

        // 订阅事件，返回 handler ID，方便取消订阅
        template <typename EventType>
        HandlerId subscribe(std::function<void(const EventType &)> handler)
        {
            auto &handlers = subscribers[typeid(EventType)];
            HandlerId id = ++handlerIdCounter;
            // 使用lambda来构造function
            handlers[id] = [handler](const Event &event)
                          { handler(static_cast<const EventType &>(event)); };
            return id;
        }

        template <typename EventType>
        void unsubscribe(HandlerId id)
        {
            auto it = subscribers.find(typeid(EventType));
            if (it != subscribers.end())
            {
                // 直接通过ID删除处理函数
                it->second.erase(id);
            }
        }

        // 触发事件
        template <typename EventType>
        void invoke(const EventType &event) const
        {
            auto it = subscribers.find(typeid(EventType));
            if (it != subscribers.end())
            {
                // 遍历哈希表中的所有处理函数
                for (const auto &[id, handler] : it->second)
                {
                    handler(event);
                }
            }
        }

    private:
        std::unordered_map<std::type_index, std::unordered_map<HandlerId, std::function<void(const Event &)>>> subscribers;
        std::atomic<HandlerId> handlerIdCounter{0};
    };
} // namespace RMEngine
