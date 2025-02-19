#pragma once

#include "core/base/singleton_wrapper.hpp"

#include <string>

namespace RMEngine
{
    // 负责管理Scene和active scene与其所有的Object
    class WorldManger : public Singleton<WorldManger>
    {
    public:
        WorldManger() = default;
        virtual ~WorldManger();

        void init();
        void clear();

        void reloadCurrentScene();
        void saveCurrentScene();

        void tick(float deltaTime);

    private:
        void loadWorld(const std::string worldUrl);
        void loadScene(const std::string sceneUrl);

        bool m_is_world_loaded = false;
        std::string m_current_wolrd_url;
    };
} // namespace RMEngine
