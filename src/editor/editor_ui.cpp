#include "editor_ui.hpp"
#include "function/window/window_system.hpp"
#include "resource/asset_manager.hpp"
#include "panel/scene_panel.hpp"
#include "panel/console_panel.hpp"
#include "panel/hierarchy_panel.hpp"
#include "panel/inspector_panel.hpp"
#include "panel/resource_panel.hpp"
#include "framework/scene/scene_manager.hpp"
#include "platform/platform_util.hpp"

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include "ImGuizmo.h"
#include "glad/glad.h"

namespace RMEngine
{
    void EditorUI::init()
    {
        // 初始化ImGui
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGuiIO &io = ImGui::GetIO(); (void)io;
        io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;   // 允许键盘导航
        io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;       // 允许停靠

        // TODO: 暂时使用官方的主题
        ImGui::StyleColorsDark();
        //ImGui::StyleColorsLight();

        // TODO：可以在这里设置字体
        // 设置自定义字体及字体大小
        ImFontConfig fontConfig;
        fontConfig.SizePixels = 18.0f;
        io.Fonts->Clear();
        std::string fontPath = AssetManager::getInstance().getAssetPath(AssetType::Font, "MapleMono/MapleMono-Medium.ttf");
        auto defautlFont = io.Fonts->AddFontFromFileTTF(fontPath.c_str(), 26.0f, &fontConfig);
        if (defautlFont == nullptr)
        {
            LOG_ERROR_CORE("Failed to load font: {0}", fontPath);
        }
        io.FontDefault = defautlFont;

        // 设置ImGui实现
        ImGui_ImplGlfw_InitForOpenGL(WindowSystem::getInstance().getWindow(), true);
        ImGui_ImplOpenGL3_Init("#version 450");

        // 初始化各个面板
        initPanels();
    }

    void EditorUI::pretick(float deltaTime)
    {
        // 开始新的ImGui帧
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
        ImGuizmo::BeginFrame();
    }

    void EditorUI::tick(float deltaTime)
    {
        // 绘制顶部菜单栏和顶层面板
        drawTopMenuBar();
        drawDockSpace();
        drawPanels(deltaTime);

        // TODO：刷新ImGui（OpenGL），将这部分代码放到外面
        ImVec4 clear_color = ImVec4(1.0f, 1.0f, 1.0f, 1.00f);
        auto& windowSystem = WindowSystem::getInstance();
        auto [display_w, display_h] = windowSystem.getWindowSize();
        glViewport(0, 0, display_w, display_h);
        glClearColor(clear_color.x * clear_color.w, clear_color.y * clear_color.w, clear_color.z * clear_color.w, clear_color.w);
        glClear(GL_COLOR_BUFFER_BIT);

        // ImGuiTest();
    }

    // 测试ImGui的DockSpace和菜单栏（已废弃）
    void EditorUI::ImGuiTest()
    {
        // 测试ImGui
        static bool show_console = true;
        static bool show_inspector = true;
        static bool show_scene = true;
    
        // 1. 顶部菜单栏
        if (ImGui::BeginMainMenuBar())
        {
            if (ImGui::BeginMenu("Window"))
            {
                ImGui::MenuItem("Console", nullptr, &show_console);
                ImGui::MenuItem("Inspector", nullptr, &show_inspector);
                ImGui::MenuItem("Scene", nullptr, &show_scene);
                ImGui::EndMenu();
            }
            ImGui::EndMainMenuBar();
        }
    
        // 2. 主窗口 + DockSpace（不包含菜单栏）
        ImGuiWindowFlags window_flags = ImGuiWindowFlags_NoDocking;
        const ImGuiViewport* viewport = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(viewport->WorkPos);
        ImGui::SetNextWindowSize(viewport->WorkSize);
        ImGui::SetNextWindowViewport(viewport->ID);
        window_flags |= ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove;
        window_flags |= ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNavFocus;
    
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
        ImGui::Begin("MainDockSpaceWindow", nullptr, window_flags);
        ImGui::PopStyleVar(2);
    
        ImGuiID dockspace_id = ImGui::GetID("MyDockSpace");
        ImGui::DockSpace(dockspace_id, ImVec2(0.0f, 0.0f));
    
        ImGui::End();
    
        // 子窗口们
        if (show_console)
        {
            ImGui::Begin("Console", &show_console);
            ImGui::Text("Console window");
            ImGui::End();
        }
    
        if (show_inspector)
        {
            ImGui::Begin("Inspector", &show_inspector);
            ImGui::Text("Inspector window");
            ImGui::End();
        }
    
        if (show_scene)
        {
            ImGui::Begin("Scene View", &show_scene);
            ImGui::Text("Scene View window");
            ImGui::End();
        }
    }

    void EditorUI::initPanels()
    {
        // 初始化各个面板
        for (auto &panelType : m_panelOrder)
        {
            switch (panelType)
            {
            case PanelType::Scene:
                m_panels[panelType] = std::make_unique<ScenePanel>();
                break;
            case PanelType::Inspector:
                m_panels[panelType] = std::make_unique<InspectorPanel>();
                break;
            case PanelType::Console:
                m_panels[panelType] = std::make_unique<ConsolePanel>();
                break;
            case PanelType::Hierarchy:
                m_panels[panelType] = std::make_unique<HierarchyPanel>();
                break;
            case PanelType::Resources:
                m_panels[panelType] = std::make_unique<ResourcePanel>();
            default:
                break;
            }
        }

        for (auto &panel : m_panels)
        {
            panel.second->init();
        }
    }

    void EditorUI::drawTopMenuBar()
    {
        // 绘制顶部菜单栏
        if (ImGui::BeginMainMenuBar())
        {
            if (ImGui::BeginMenu("Scene"))
            {
                if(ImGui::MenuItem("New", "Ctrl+N"))
                {

                }
                if(ImGui::MenuItem("Open", "Ctrl+O"))
                {
                    const char sceneFilter[] = "Scene File\0*.scene\0";
                    auto filePath = RMEngine::openFileDialog(sceneFilter);
                    if(!filePath.empty())
                    {
                        LOG_INFO_CORE("Select Open File Path: {0}", filePath.string());
                        SceneManager::getInstance().loadScene(filePath);
                    }
                }
                if(ImGui::MenuItem("Save", "Ctrl+S"))
                {
                    const char sceneFilter[] = "SceneFIle\0*.scene\0";
                    auto filePath = RMEngine::saveFileDialog(sceneFilter);
                    if(!filePath.empty())
                    {
                        LOG_INFO_CORE("Select Save File Path: {0}", filePath.string());
                        SceneManager::getInstance().saveScene(filePath);
                    }
                }
                ImGui::EndMenu();
            }
            if (ImGui::BeginMenu("Edit"))
            {
                // 后续需要可以使用命令模式做一个
                ImGui::MenuItem("Undo", "Ctrl+Z");
                ImGui::MenuItem("Redo", "Ctrl+Y");
                ImGui::EndMenu();
            }
            if (ImGui::BeginMenu("Help"))
            {
                ImGui::MenuItem("About", "F1");
                ImGui::EndMenu();
            }
            ImGui::EndMainMenuBar();
        }
    }

    void EditorUI::drawDockSpace()
    {
        // 绘制DockSpace
        ImGuiWindowFlags window_flags = ImGuiWindowFlags_NoDocking;
        const ImGuiViewport* viewport = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(viewport->WorkPos);
        ImGui::SetNextWindowSize(viewport->WorkSize);
        ImGui::SetNextWindowViewport(viewport->ID);
        window_flags |= ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove;
        window_flags |= ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNavFocus;
    
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
        ImGui::Begin("MainDockSpaceWindow", nullptr, window_flags);
        ImGui::PopStyleVar(2);

        ImGuiID dockspace_id = ImGui::GetID("MyDockSpace");
        ImGui::DockSpace(dockspace_id, ImVec2(0.0f, 0.0f));
        ImGui::End();
    }

    void EditorUI::drawPanels(float deltaTime)
    {
        // 绘制各个面板，暂时将布局逻辑放在这里
        for (auto &panelType : m_panelOrder)
        {
            auto panel = m_panels.find(panelType);
            if (panel != m_panels.end())
            {
                panel->second->tick(deltaTime);
            }
        }
    }

    void EditorUI::drawScenePanel(float deltaTime)
    {
        // 渲染 Scene 面板
        auto &scenePanel = m_panels[PanelType::Scene];
        scenePanel->tick(deltaTime);
    }

    void EditorUI::present()
    {
        // 渲染ImGui
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    }

    void EditorUI::clear()
    {
        // 清理ImGui
        for (auto &panel : m_panels)
        {
            panel.second->clear();
        }
        m_panels.clear();

        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();
    }
} // namespace RMEngine
