#pragma

#include "core/base/singleton_wrapper.hpp"

// 负责管理Scene和active scene与其所有的Object
class WorldManger : public Singleton<WorldManger>
{
    public:
        WorldManger() = default;
        ~WorldManger();

        void init();
        void clear();

        void reloadCurrentScene();
        void saveCurrentScene();

        void tick(float deltaTime);
};