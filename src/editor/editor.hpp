#pragma once

#include "engine.hpp"
#include "editor_ui.hpp"
#include "core/base/singleton_wrapper.hpp"
#include "core/base/ptr_macro.hpp"


namespace RMEngine
{
    class Editor
    {
    public:
        Editor() = default;
        ~Editor() = default;

        void init(Ptr<Engine> engine);
        void run();
        void shutdown();
        void clear();

    private:
        std::shared_ptr<Engine> m_engine;
        // TODO: 改成指针
        EditorUI m_editorUI;
        bool m_isRunning = false;
    };
} // namespace RMEngine
