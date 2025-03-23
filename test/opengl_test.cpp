#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glfw/glfw3.h>

#include <filesystem>
#include <iostream>
#include <fstream>
#include <sstream>
#include <iostream>
#include <thread>
#include <glm/gtc/matrix_transform.hpp>

#include "function/render/opengl_mesh.hpp"
#include "opengl_test.hpp"

using namespace RMEngine;

struct Transform
{
    glm::vec3 position{0.0f};
    glm::vec3 rotationEular{0.0f};
    glm::vec3 scale{1.0f};

    glm::mat4 getModelMatrix() const
    {
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, position);
        model = glm::rotate(model, glm::radians(rotationEular.x), glm::vec3(1.0f, 0.0f, 0.0f));
        model = glm::rotate(model, glm::radians(rotationEular.y), glm::vec3(0.0f, 1.0f, 0.0f));
        model = glm::rotate(model, glm::radians(rotationEular.z), glm::vec3(0.0f, 0.0f, 1.0f));
        model = glm::scale(model, scale);
        return model;
    }
};

// 可被渲染的数据对象（包括UI）
struct Renderable
{
    Transform transform;
    const Mesh &mesh;
};

const int SCR_WIDTH = 800;
const int SCR_HEIGHT = 600;
const std::string assetDir = "../asset";
Camera camera;
// Vertex shader source code
const char *vertexShaderSource = R"(
        #version 450 core
        layout(location = 0) in vec3 aPos;
        layout(location = 1) in vec3 aColor;
        out vec3 vertexColor;
        void main()
        {
            gl_Position = vec4(aPos, 1.0);
            vertexColor = aColor;
        }
    )";

// Fragment shader source code
const char *fragmentShaderSource = R"(
        #version 450 core
        in vec3 vertexColor;
        out vec4 FragColor;
        void main()
        {
            FragColor = vec4(vertexColor, 1.0);
        }
    )";

// forward declaration
std::string loadShaderFile(const std::string &path);

void framebuffer_size_callback(GLFWwindow *window, int width, int height)
{
    glViewport(0, 0, width, height);
}

GLuint getShaderProgram(const std::string &name,
    const std::string &vertPath,
    const std::string &fragPath,
    const std::string &geomPath);

int opengl_test()
{
    if (!glfwInit())
    {
        std::cout << "Failed to initialize GLFW" << std::endl;
        return -1;
    }

    // Request OpenGL 4.5 Core Context
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow *window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "OpenGL Test", NULL, NULL);
    if (!window)
    {
        std::cout << "Failed to create window" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    // Compile and link the shader program
    std::string vertPath = "default.vs";
    std::string fragPath = "default.fs";
    GLuint shaderProgram = getShaderProgram("default", vertPath, fragPath, "");

    // set up camera
    camera.setZoom(90.0, SCR_WIDTH / SCR_HEIGHT);
    camera.lookAt(glm::vec3(0.0f, 0.0f, 5.0f), glm::vec3(0.0f, 0.0f, 0.0f));

    // Setup vertex data for a triangle (position and color)
    Mesh triangleMesh;
    triangleMesh.vertices = {
        {{ 0.0f,  0.5f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{ 0.5f, -0.5f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{-0.5f, -0.5f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}}
    };
    triangleMesh.indices = { 0, 1, 2 };

    GLuint VAO, VBO, EBO;
    glCreateVertexArrays(1, &VAO);
    glCreateBuffers(1, &VBO);
    glCreateBuffers(1, &EBO);

    // 假设每个 Vertex 包含：position(vec3), normal(vec3), uv(vec2), tangent(vec3), bitangent(vec3)
    // 上传顶点数据到 VBO（使用 DSA） 
    glNamedBufferStorage(VBO, triangleMesh.vertices.size() * sizeof(Vertex),
                           triangleMesh.vertices.data(), GL_DYNAMIC_STORAGE_BIT);

    // 将 VBO 绑定到 VAO 的 binding index 0，步长为 sizeof(Vertex)
    glVertexArrayVertexBuffer(VAO, 0, VBO, 0, sizeof(Vertex));

    // Position attribute: 位置在 location 0, 3 个浮点数, 偏移量为 offsetof(Vertex, position)
    std::cout << "Offset of position: "    << offsetof(Vertex, position)  << std::endl;
    std::cout << "Offset of normal: "      << offsetof(Vertex, normal)    << std::endl;
    std::cout << "Offset of uv: "  << offsetof(Vertex, uv)<< std::endl;
    std::cout << "Offset of tangent: "     << offsetof(Vertex, tangent)   << std::endl;
    std::cout << "Offset of bitangent: "   << offsetof(Vertex, bitangent) << std::endl;

    glEnableVertexArrayAttrib(VAO, 0);
    glVertexArrayAttribFormat(VAO, 0, 3, GL_FLOAT, GL_FALSE, offsetof(Vertex, position));
    glVertexArrayAttribBinding(VAO, 0, 0);

    // Normal attribute: location 1, 3 floats, offset = offsetof(Vertex, normal)
    glEnableVertexArrayAttrib(VAO, 1);
    glVertexArrayAttribFormat(VAO, 1, 3, GL_FLOAT, GL_FALSE, offsetof(Vertex, normal));
    glVertexArrayAttribBinding(VAO, 1, 0);

    // UV attribute: location 2, 2 floats, offset = offsetof(Vertex, uv)
    glEnableVertexArrayAttrib(VAO, 2);
    glVertexArrayAttribFormat(VAO, 2, 2, GL_FLOAT, GL_FALSE, offsetof(Vertex, uv));
    glVertexArrayAttribBinding(VAO, 2, 0);

    // Tangent attribute: location 3, 3 floats, offset = offsetof(Vertex, tangent)
    glEnableVertexArrayAttrib(VAO, 3);
    glVertexArrayAttribFormat(VAO, 3, 3, GL_FLOAT, GL_FALSE, offsetof(Vertex, tangent));
    glVertexArrayAttribBinding(VAO, 3, 0);

    // Bitangent attribute: location 4, 3 floats, offset = offsetof(Vertex, bitangent)
    glEnableVertexArrayAttrib(VAO, 4);
    glVertexArrayAttribFormat(VAO, 4, 3, GL_FLOAT, GL_FALSE, offsetof(Vertex, bitangent));
    glVertexArrayAttribBinding(VAO, 4, 0);

    // 上传索引数据到 EBO（使用 DSA）
    glNamedBufferStorage(EBO, triangleMesh.indices.size() * sizeof(unsigned int),
                           triangleMesh.indices.data(), GL_DYNAMIC_STORAGE_BIT);
    // 将 EBO 绑定到 VAO（使用 DSA）
    glVertexArrayElementBuffer(VAO, EBO);

    // 将创建的 buffer 对象赋值给 mesh 对应的属性成员
    triangleMesh.vao = VAO;

    // Unbind VAO
    glBindVertexArray(0);

    // Render loop
    while (!glfwWindowShouldClose(window))
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
        // Set clear color to black
        glViewport(0, 0, SCR_WIDTH, SCR_HEIGHT);
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(shaderProgram);
        // set up camera matrix
        glm::mat4 view = camera.getViewMatrix();
        glm::mat4 projection = camera.getProjectionMatrix();
        glm::mat4 model = glm::mat4(1.0f);
        GLint modelLoc = glGetUniformLocation(shaderProgram, "model");
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, &model[0][0]);
        GLint viewLoc = glGetUniformLocation(shaderProgram, "view");
        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, &view[0][0]);
        GLint projLoc = glGetUniformLocation(shaderProgram, "projection");
        glUniformMatrix4fv(projLoc, 1, GL_FALSE, &projection[0][0]);

        // // Print view matrix
        // std::cout << "View Matrix:" << std::endl;
        // for (int i = 0; i < 4; i++) {
        //     for (int j = 0; j < 4; j++) {
        //     std::cout << view[i][j] << " ";
        //     }
        //     std::cout << std::endl;
        // }  

        // // Print projection matrix
        // std::cout << "Projection Matrix:" << std::endl;
        // for (int i = 0; i < 4; i++) {
        //     for (int j = 0; j < 4; j++) {
        //     std::cout << projection[i][j] << " ";
        //     }
        //     std::cout << std::endl;
        // }

        glBindVertexArray(VAO);
        // glDrawArrays(GL_TRIANGLES, 0, 3);
        glDrawElements(GL_TRIANGLES, 3, GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Cleanup
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    glDeleteProgram(shaderProgram);

    glfwTerminate();
    return 0;
}

// -----------------------------------------------Load shader source code from file-----------------------------------------
std::string loadShaderFile(const std::string &path)
{
    auto absPath = std::filesystem::absolute("C:\\Users\\90457\\Favorites\\Learning\\CG\\GAMES104\\rmEngine\\rmEngine\\asset\\shader\\glsl\\" + path).string();
    std::ifstream shaderFile;
    shaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
    try
    {
        shaderFile.open(absPath);
        std::stringstream shaderStream;
        shaderStream << shaderFile.rdbuf();
        shaderFile.close();
        return shaderStream.str();
    }
    catch (std::ifstream::failure &e)
    {
        std::cerr << "ERROR::SHADER::FILE_NOT_SUCCESSFULLY_READ: " << absPath << std::endl;
        return "";
    }
}

GLuint getShaderProgram(const std::string &name,
                        const std::string &vertPath,
                        const std::string &fragPath,
                        const std::string &geomPath)
{
    // Load shader source code
    std::string vertCode;
    std::string fragCode;
    if (vertPath.empty())
    {
        vertCode = vertexShaderSource;
    }
    else
    {
        vertCode = loadShaderFile(vertPath);
    }
    if (fragPath.empty())
    {
        fragCode = fragmentShaderSource;
    }
    else
    {
        fragCode = loadShaderFile(fragPath);
    }

    std::string geomCode = "";
    if (!geomPath.empty())
    {
        geomCode = loadShaderFile(geomPath);
    }

    // Create and compile the vertex shader
    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    const char *vertexSource = vertCode.c_str();
    glShaderSource(vertexShader, 1, &vertexSource, nullptr);
    glCompileShader(vertexShader);
    GLint success;
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        char infoLog[512];
        glGetShaderInfoLog(vertexShader, 512, nullptr, infoLog);
        std::cout << "ERROR::VERTEX_SHADER::COMPILATION_FAILED\n"
                  << infoLog << std::endl;
    }

    // Create and compile the fragment shader
    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    const char *fragmentSource = fragCode.c_str();
    glShaderSource(fragmentShader, 1, &fragmentSource, nullptr);
    glCompileShader(fragmentShader);
    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        char infoLog[512];
        glGetShaderInfoLog(fragmentShader, 512, nullptr, infoLog);
        std::cout << "ERROR::FRAGMENT_SHADER::COMPILATION_FAILED\n"
                  << infoLog << std::endl;
    }

    // Create and compile the geometry shader if provided
    GLuint geometryShader = 0;
    if (!geomCode.empty())
    {
        geometryShader = glCreateShader(GL_GEOMETRY_SHADER);
        const char *geometrySource = geomCode.c_str();
        glShaderSource(geometryShader, 1, &geometrySource, nullptr);
        glCompileShader(geometryShader);
        glGetShaderiv(geometryShader, GL_COMPILE_STATUS, &success);
        if (!success)
        {
            char infoLog[512];
            glGetShaderInfoLog(geometryShader, 512, nullptr, infoLog);
            std::cout << "ERROR::GEOMETRY_SHADER::COMPILATION_FAILED\n"
                      << infoLog << std::endl;
        }
    }

    // Link the shaders into a shader program
    GLuint shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    if (geometryShader != 0)
        glAttachShader(shaderProgram, geometryShader);
    glLinkProgram(shaderProgram);
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (!success)
    {
        char infoLog[512];
        glGetProgramInfoLog(shaderProgram, 512, nullptr, infoLog);
        std::cout << "ERROR::SHADER_PROGRAM::LINKING_FAILED\n"
                  << infoLog << std::endl;
    }

    // Clean up shaders now that they've been linked
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
    if (geometryShader != 0)
        glDeleteShader(geometryShader);

    return shaderProgram;
}