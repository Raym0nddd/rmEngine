#pragma once

#include "../object/object.hpp"
#include "resource/res_objects/objectRes.hpp"
#include <memory>
#include <string>
#include <unordered_map>


namespace RMEngine
{
    class GameObject;
    class ObjectRes;

    using SceneObjectsMap = std::unordered_map<GameObject, std::shared_ptr<GameObject>>;

    class Scene
    {
    public:
        virtual ~Scene() {}

        bool load(const std::string&);
        bool unload();

        bool save();

        void tick(float deltaTime);

        const std::string& getSceneResUrl() const 
        {
            return;
        }
        const SceneObjectsMap& getAllObjects() const
        {
            
        }


    protected:
        void clear();

        
    }    
} // namespace RMEngine
