#pragma once

#include <glm/glm.hpp>
#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>

namespace RMEngine
{
    class RMOpenglCamera
    {
    public:
        enum class CameraMovement
        {
            Forward,
            Backward,
            Left,
            Right,
            Up,
            Down,

            Count   // 用来统计枚举量的个数，不可删除
        };

        RMOpenglCamera(
            glm::vec3 position = glm::vec3(0.f, 0.f, 0.f), 
            glm::vec3 worldUp = glm::vec3(0.f, 0.f, 1.f), 
            float yaw = -90.f, 
            float pitch = 0.f)
        {
            m_position = position;
            m_world_up = worldUp;
            m_pitch = pitch;
            m_yaw = yaw;
            updateByYawPitch();
            m_current_mode = CameraMode::Editor;      // 默认Editor模式
        }

        ~RMOpenglCamera();

        void lookAt(
            const glm::vec3& position, 
            const glm::vec3& target, 
            const glm::vec3& up = glm::vec3(0.f, 0.f, 1.f))
        {
            m_world_up = up;
            m_position = position;
            m_forward = glm::normalize(target - position);
            m_right = glm::normalize(glm::cross(m_forward, m_world_up));
            m_up = glm::normalize(glm::cross(m_right, m_forward));
        }

        glm::mat4 getViewMatrix()
        {
            auto viewMatrix = glm::mat4(1.f);
            if(m_current_mode == CameraMode::Editor)
            {
                viewMatrix = glm::lookAt(m_position, m_position + m_forward, m_up);
            }
            else
            {
                // TODO：后续增加在playMode返回主摄像头的viewMatrix（同时维护多个viewMatrix??）
            }

            return viewMatrix;
        }

        void move(float deltaTime)
        {
            // 根据当前state决定移动方向，根据设置的速度进行移动
        }

#pragma region 键鼠输入处理
        void setState(CameraMovement state)
        {
            int index = static_cast<int>(state);
            if(index >= MOVEMENT_COUNT)
                return;
            m_current_state[index] = true;
        }
        void processMouseMovement(float offsetX, float offsetY)
        {
            offsetX *= m_mouse_sensity;
            offsetY *= m_mouse_sensity;

            m_yaw += offsetX;
            m_pitch += offsetY;
            // 限制pitch，防止颠倒
            if(m_yaw >= MAX_PITCH)
                m_yaw = MAX_PITCH;
            else if(m_yaw <= -MAX_PITCH)
                m_yaw = -MAX_PITCH;

            updateByYawPitch();
        }
        // 滚轮控制相机Zoom
        void processMouseScroll(float offsetY)
        {
            m_fovy += (2 * offsetY);
            if(m_fovy >= MAX_FOV)
                m_fovy = MAX_FOV;
            else if(m_fovy <= MIN_FOV)
                m_fovy = MIN_FOV;
        }
#pragma endregion

    private:
        static constexpr int MOVEMENT_COUNT = static_cast<int>(CameraMovement::Count);

        static constexpr float MIN_FOV = 10.f;
        static constexpr float MAX_FOV = 89.f;
        static constexpr float MAX_PITCH = 89.0f;

        glm::vec3 m_position;
        glm::vec3 m_world_up;
        glm::vec3 m_up;
        glm::vec3 m_right;
        glm::vec3 m_forward;
        float m_yaw;
        float m_pitch;

        float m_fovx;
        float m_fovy;
        float m_aspect;

        float m_znear;
        float m_zfar;

        enum class CameraMode
        {
            Play,
            Editor
        };
        CameraMode m_current_mode;

        bool m_current_state[MOVEMENT_COUNT];
        float m_mouse_sensity;
        float m_move_speed;

        // 根据传入的 pitch和 yaw重新计算成员向量属性
        void updateByYawPitch()
        {
            float x = cos(glm::radians(m_pitch)) * cos(glm::radians(m_yaw)); 
            float y = sin(glm::radians(m_pitch));
            float z = cos(glm::radians(m_pitch)) * sin(glm::radians(m_yaw));
            m_forward = glm::normalize(glm::vec3(x, y, z));
            m_right = glm::normalize(glm::cross(m_forward, m_world_up));
            m_up = glm::normalize(glm::cross(m_right, m_forward));
        }


    };
} // namespace RMEngine
