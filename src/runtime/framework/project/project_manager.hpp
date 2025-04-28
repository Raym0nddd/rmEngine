#pragma once
#include "core/base/singleton_wrapper.hpp"
#include "framework/project/project.hpp"

#include <string>

namespace RMEngine
{
    class ProjectManager : public Singleton<ProjectManager>
    {
    public:
        ProjectManager() = default;
        virtual ~ProjectManager() = default;

        void init(const std::string& projectPath);
        void clear();

        void loadProject();
        void saveProject();
    };
} // namespace RMEngine
