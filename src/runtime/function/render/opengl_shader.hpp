#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

#include "core/base/marco.hpp"

namespace RMEngine
{
    class OpenglShaderPrograme
    {
    public:
        static constexpr const char *CHECK_TYPE_VERTEX = "VERTEX";
        static constexpr const char *CHECK_TYPE_FRAGMENT = "FRAGMENT";
        static constexpr const char *CHECK_TYPE_GEOMETRY = "GEOMETRY";
        static constexpr const char *CHECK_TYPE_PROGRAME = "PROGRAME";

        unsigned int m_programeId;
        OpenglShaderPrograme() = default;
        ~OpenglShaderPrograme() = default;

        void init(const char *vertexPath, const char *fragmentPath, const char *geometryPath = nullptr)
        {
            // 从文件中读取着色器代码
            std::string vShaderCodeStr;
            std::string fShaderCodeStr;
            std::string gShaderCodeStr;
            std::ifstream vShaderFile;
            std::ifstream fShaderFile;
            std::ifstream gShaderFile;
            // 保证ifstream对象可以抛出异常：
            vShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
            fShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
            gShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);

            try
            {
                // 打开文件，并读取为流对象
                vShaderFile.open(vertexPath);
                fShaderFile.open(fragmentPath);
                std::stringstream vShaderStream, fShaderStream;
                vShaderStream << vShaderFile.rdbuf();
                fShaderStream << fShaderFile.rdbuf();
                vShaderFile.close();
                fShaderFile.close();

                // 流对象内容转为string对象
                vShaderCodeStr = vShaderStream.str();
                fShaderCodeStr = fShaderStream.str();

                // 如果有几何着色器
                if (geometryPath)
                {
                    gShaderFile.open(geometryPath);
                    std::stringstream gShaderStream;
                    gShaderStream << gShaderFile.rdbuf();
                    gShaderCodeStr = gShaderStream.str();
                }
            }
            catch (std::ifstream::failure e)
            {
                LOG_ERROR_CORE("File is not read succesfully, with failue: " + std::string(e.what()));
            }

            // 编译着色器
            const char *vShaderCode = vShaderCodeStr.c_str();
            const char *fShaderCode = fShaderCodeStr.c_str();
            unsigned int vertex, fragment, geometry = -1;

            vertex = glCreateShader(GL_VERTEX_SHADER);
            glShaderSource(vertex, 1, &vShaderCode, nullptr);
            glCompileShader(vertex);
            checkCompileErrors(vertex, CHECK_TYPE_VERTEX);
            fragment = glCreateShader(GL_FRAGMENT_SHADER);
            glShaderSource(fragment, 1, &fShaderCode, nullptr);
            glCompileShader(fragment);
            checkCompileErrors(fragment, CHECK_TYPE_FRAGMENT);
            if (geometryPath)
            {
                const char *gShaderCode = gShaderCodeStr.c_str();
                geometry = glCreateShader(GL_GEOMETRY_SHADER);
                glShaderSource(geometry, 1, &gShaderCode, nullptr);
                glCompileShader(geometry);
                checkCompileErrors(geometry, CHECK_TYPE_GEOMETRY);
            }

            // 链接着色器程序
            m_programeId = glCreateProgram();
            glAttachShader(m_programeId, vertex);
            glAttachShader(m_programeId, fragment);
            if (geometry != -1)
                glAttachShader(m_programeId, geometry);
            glLinkProgram(m_programeId);
            checkCompileErrors(m_programeId, CHECK_TYPE_PROGRAME);

            m_is_init = true;
            glDeleteShader(vertex);
            glDeleteShader(fragment);
            if (geometry != -1)
                glDeleteShader(geometry);
        }

        void use()
        {
            if (!m_is_init)
            {
                LOG_ERROR_CORE("Shader is not initiated when being used!");
                return;
            }

            glUseProgram(m_programeId);
        }
#pragma region 设置全局变量的接口
        inline void setBool(const std::string name, bool val) const
        {
            glUniform1i(glGetUniformLocation(m_programeId, name.c_str()), val);
        }
        inline void setInt(const std::string name, int val) const
        {
            glUniform1i(glGetUniformLocation(m_programeId, name.c_str()), val);
        }
        inline void setFloat(const std::string name, float val) const
        {
            glUniform1f(glGetUniformLocation(m_programeId, name.c_str()), val);
        }
        inline void setVec2(const std::string name, const glm::vec2 &val) const
        {
            glUniform2fv(glGetUniformLocation(m_programeId, name.c_str()), 1, &val[0]);
        }
        inline void setVec2(const std::string name, float x, float y) const
        {
            glUniform2f(glGetUniformLocation(m_programeId, name.c_str()), x, y);
        }
        inline void setVec3(const std::string name, const glm::vec3 &val) const
        {
            glUniform3fv(glGetUniformLocation(m_programeId, name.c_str()), 1, &val[0]);
        }
        inline void setVec3(const std::string name, float x, float y, float z) const
        {
            glUniform3f(glGetUniformLocation(m_programeId, name.c_str()), x, y, z);
        }
        inline void setVec4(const std::string name, const glm::vec4 val) const
        {
            glUniform4fv(glGetUniformLocation(m_programeId, name.c_str()), 1, &val[0]);
        }
        inline void setVec4(const std::string name, float x, float y, float z, float w) const
        {
            glUniform4f(glGetUniformLocation(m_programeId, name.c_str()), x, y, z, w);
        }
        inline void setMat2(const std::string name, glm::mat2 &mat) const
        {
            glUniformMatrix2fv(glGetUniformLocation(m_programeId, name.c_str()), 1, GL_FALSE, &mat[0][0]);
        }
        inline void setMat3(const std::string name, glm::mat3 &mat) const
        {
            glUniformMatrix3fv(glGetUniformLocation(m_programeId, name.c_str()), 1, GL_FALSE, &mat[0][0]);
        }
        inline void setMat4(const std::string name, glm::mat4 &mat) const
        {
            glUniformMatrix4fv(glGetUniformLocation(m_programeId, name.c_str()), 1, GL_FALSE, &mat[0][0]);
        }
#pragma endregion

    private:
        bool m_is_init = false;

        static constexpr int COMPILE_LOG_BUFFER_SIZE = 1024;
        // 检查：shader是否编译成功/链接成功
        void checkCompileErrors(GLuint shader, std::string type)
        {
            GLint success;
            GLchar infoLog[COMPILE_LOG_BUFFER_SIZE];
            if (type == CHECK_TYPE_PROGRAME)
            {
                glGetProgramiv(shader, GL_LINK_STATUS, &success);
                if (!success)
                {
                    glGetProgramInfoLog(shader, COMPILE_LOG_BUFFER_SIZE, nullptr, infoLog);
                    LOG_ERROR_CORE("program linking error! with type of {}, msg: \n{}", type, infoLog);
                    exit(-1);
                }
                else
                {
                    LOG_INFO_CORE("program linking success!");
                }
            }
            else
            {
                glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
                if (!success)
                {
                    glGetShaderInfoLog(shader, COMPILE_LOG_BUFFER_SIZE, nullptr, infoLog);
                    LOG_ERROR_CLIENT("shader compile error! with type of {}, msg: \n{}", type, infoLog);
                }
                else
                {
                    LOG_INFO_CORE("shader compile success!");
                }
            }
        }
    };
} // namespace RMEngine
