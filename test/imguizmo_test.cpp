#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <imgui.h>
#include "imgui_impl_glfw.h"    // ImGui GLFW实现
#include "imgui_impl_opengl3.h" // ImGui OpenGL3实现
#include <ImGuizmo.h>
#include <cmath>
#include <iostream>
#include <glm/glm.hpp>

void CreatePerspectiveMatrix(float *m, float fov, float aspect, float nearPlane, float farPlane)
{
    float f = 1.0f / tan(fov * 0.5f);
    float nf = 1.0f / (nearPlane - farPlane);

    m[0] = f / aspect;
    m[1] = 0.0f;
    m[2] = 0.0f;
    m[3] = 0.0f;
    m[4] = 0.0f;
    m[5] = f;
    m[6] = 0.0f;
    m[7] = 0.0f;
    m[8] = 0.0f;
    m[9] = 0.0f;
    m[10] = (farPlane + nearPlane) * nf;
    m[11] = -1.0f;
    m[12] = 0.0f;
    m[13] = 0.0f;
    m[14] = 2.0f * farPlane * nearPlane * nf;
    m[15] = 0.0f;
}

void imguizmo_test()
{
    // Define a dummy view and projection matrix (for real applications, use your camera matrices)
    static float viewMatrix[16] = {
        1, 0, 0, 0,
        0, 1, 0, 0,
        0, 0, 1, 0,
        0, 0, 0, 1};

    // Create a perspective projection matrix
    static float projectionMatrix[16];
    CreatePerspectiveMatrix(projectionMatrix, 45.0f * 3.14159f / 180.0f, 800.0f / 600.0f, 0.1f, 100.0f);

    // Define an object's transform matrix (identity matrix as starting point)
    static float objectMatrix[16] = {
        1, 0, 0, 0,
        0, 1, 0, 0,
        0, 0, 1, 0,
        0, 0, 0, 1};

    if (!glfwInit())
    {
        return;
    }

    GLFWwindow *window = glfwCreateWindow(800, 600, "ImGuizmo Demo", nullptr, nullptr);
    if (!window)
    {
        glfwTerminate();
        return;
    }
    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        printf("Failed to initialize GLAD\n");
        glfwTerminate();
        return;
    }



    // Setup Dear ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO &io = ImGui::GetIO();

    // Setup Dear ImGui style
    ImGui::StyleColorsDark();

    // Initialize platform/renderer backends for GLFW and OpenGL3
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 130");

    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
        ImGuizmo::BeginFrame();

        // ------ Begin & End block for ImGuizmo demo (insert the user's ImGui window logic here) ------
        {
            // Begin an ImGui window for the ImGuizmo demo
            ImGui::Begin("ImGuizmo Test");

            // Get the current window's position and size
            ImVec2 windowPos = ImGui::GetWindowPos();
            ImVec2 windowSize = ImGui::GetWindowSize();

            // Set the ImGuizmo context to use the current window's viewport
            ImGuizmo::SetOrthographic(false);
            ImGuizmo::SetDrawlist();
            // Set the manipulation area to match the window's viewport
            ImGuizmo::SetRect(windowPos.x, windowPos.y, windowSize.x, windowSize.y);

            // Use ImGuizmo to manipulate the object in translation mode (choose TRANSLATE, ROTATE, or SCALE)
            ImGuizmo::Manipulate(viewMatrix, projectionMatrix, ImGuizmo::TRANSLATE, ImGuizmo::LOCAL, objectMatrix);

            // Optionally, display a simple message while manipulating
            if (ImGuizmo::IsUsing())
            {
                ImGui::Text("Object is being manipulated");
            }

            ImGuizmo::DrawCubes(viewMatrix, projectionMatrix, &objectMatrix[0], 1); // Draw the object cube
            ImGuizmo::DrawGrid(viewMatrix, projectionMatrix, &objectMatrix[0], 1); // Draw the grid

            ImGui::End();
        }
        // ------------------------------------------------------------------------------------------

        ImGui::Render();
        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClearColor(0.45f, 0.55f, 0.6f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();
}