#pragma once
#include "core/base/macro.hpp"
#include "function/debug/debug_system.hpp"

#include <glm/glm.hpp>
#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>
#include <array>

namespace RMEngine
{
    class Camera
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

            Count // 用来统计枚举量的个数，不可删除
        };
        enum class CameraMode
        {
            Play,
            Editor,
        };

        Camera(
            glm::vec3 position = glm::vec3(0.f, 0.f, 0.f),
            glm::vec3 worldUp = glm::vec3(0.f, 1.f, 0.f),
            float yaw = 0.f,
            float pitch = 0.f)
        {
            m_position = position;
            m_world_up = worldUp;
            m_pitch = pitch;
            m_yaw = yaw;
            updateByYawPitch();
            m_current_mode = CameraMode::Editor; // 默认Editor模式
        }

        ~Camera() = default;

        void lookAt(
            const glm::vec3 &position,
            const glm::vec3 &target,
            const glm::vec3 &up = glm::vec3(0.f, 1.f, 0.f))
        {
            m_world_up = up;
            m_position = position;
            if (glm::length(target - position) < 0.01)
            {
                LOG_ERROR_CORE("Camera lookAt target is too close to position!");
                return;
            }
            m_forward = glm::normalize(target - position);
            m_right = glm::normalize(glm::cross(m_forward, m_world_up));
            m_up = glm::normalize(glm::cross(m_right, m_forward));

            updateByVector();
            // LOG_DEBUG_CORE("Camera LookAt: position {0}, {1}, {2}; target {3}, {4}, {5}; forward: {6}, {7}, {8}; right: {9}, {10}, {11}; up: {12}, {13}, {14}",
            //                 m_position.x, m_position.y, m_position.z, target.x, target.y, target.z,
            //                 m_forward.x, m_forward.y, m_forward.z, m_right.x, m_right.y, m_right.z, m_up.x, m_up.y, m_up.z);
        }

        glm::vec3 getPosition()
        {
            return m_position;
        }
        glm::vec3 getForward()
        {
            return m_forward;
        }
        glm::vec3 getRight()
        {
            return m_right;
        }

        glm::mat4 getViewMatrix()
        {
            // LOG_DEBUG_CORE("Camera at {0}, {1}, {2} look forward {3}, {4}, {5}, right {6}, {7}, {8}",
            //    m_position.x, m_position.y, m_position.z, m_forward.x, m_forward.y, m_forward.z, m_right.x, m_right.y, m_right.z);

            auto viewMatrix = glm::mat4(1.f);
            if (m_current_mode != CameraMode::Play)
            {
                viewMatrix = glm::lookAt(m_position, m_position + m_forward, m_up);
            }

            return viewMatrix;
        }

        glm::mat4 getProjectionMatrix()
        {
            // LOG_DEBUG_CORE("Camera Projection: fovy: {0}, aspect: {1}, znear: {2}, zfar: {3}", m_fovy, m_aspect, m_znear, m_zfar);
            return glm::perspective(glm::radians(m_fovy / 2), m_aspect, m_znear, m_zfar);
        }

        void setZoom(float fovy, float aspectRatio)
        {
            m_fovy = fovy;
            m_aspect = aspectRatio;
            m_fovx = atan(tan(fovy / 2) * aspectRatio) * 2.0;
            // LOG_DEBUG_CORE("Camera Zoom: fovy: {0}, aspect: {1}", m_fovy, m_aspect);
        }

        void setPosition(glm::vec3 position)
        {
            m_position = position;
        }

        void setMode(CameraMode mode)
        {
            m_current_mode = mode;
        }

        void tick(float deltaTime)
        {
            // LOG_DEBUG_CORE("Camera Tick: frame_id {0}, camera_pos: {1}, {2}, {3}, yaw: {4}, pitch: {5};\
            //     forward: {6}, {7}, {8}; right: {9}, {10}, {11}; up: {12}, {13}, {14}",
            //                frame_id, m_position.x, m_position.y, m_position.z, m_yaw, m_pitch,
            //                m_forward.x, m_forward.y, m_forward.z, m_right.x, m_right.y, m_right.z,
            //                m_up.x, m_up.y, m_up.z);

            // 根据当前state决定移动方向，根据设置的速度进行移动
            // auto frame_id = DebugTool::frameCount;
            glm::vec3 direction(0.0f);

            for (int i = 0; i < MOVEMENT_COUNT; i++)
            {
                if (m_current_state[i])
                {
                    direction += CameraMovementVectors[i];
                }
            }
            if (glm::length(direction) > 0)
            {
                adjustMoveSpeed(deltaTime, true);
                direction = glm::normalize(direction);
                // 按照当前的方向移动
                auto moveDistance = m_move_speed * deltaTime;
                direction = glm::normalize(direction.x * m_right + direction.y * m_up + direction.z * m_forward);
                m_position += moveDistance * direction;

                // LOG_DEBUG_CORE("Camera Move: frame_id: {0}; distance: {1}, direction: ({2}, {3}, {4}); deltaTime: {5}; moveSpeed: {6}, acceleration: {7} ",
                            //    frame_id++,
                            //    moveDistance, direction.x, direction.y, direction.z,
                            //    deltaTime, m_move_speed, m_acceleration);
            }
            else
            {
                // LOG_DEBUG_CORE("Camera Move: frame_id: {0}; no movement", frame_id++);
                // 重置速度
                adjustMoveSpeed(deltaTime, false);
            }

            // 清空状态
            clearState();
        }

#pragma region 键鼠输入处理
        void setState(CameraMovement state, bool status)
        {
            int index = static_cast<int>(state);
            if (index >= MOVEMENT_COUNT)
                return;
            m_current_state[index] = status;
        }
        void clearState()
        {
            for (int i = 0; i < MOVEMENT_COUNT; i++)
            {
                m_current_state[i] = false;
            }

            // 重置加速状态
            UpdateAcceleration(false);
        }
        void processMouseMovement(float offsetX, float offsetY)
        {
            offsetX *= m_mouse_sensity;
            offsetY *= m_mouse_sensity;

            m_pitch += offsetY;
            m_yaw += offsetX;
            // 限制pitch，防止颠倒
            if (m_pitch >= MAX_PITCH)
                m_pitch = MAX_PITCH;
            else if (m_pitch <= (-MAX_PITCH))
                m_pitch = (-MAX_PITCH);

            updateByYawPitch();
            // LOG_DEBUG_CORE("Camera Rotate: forward {0}, {1}, {2}; yaw {3} pitch {4}", m_forward.x, m_forward.y, m_forward.z, m_yaw, m_pitch);
        }
        // 滚轮控制相机Zoom
        void processMouseScroll(float offsetY)
        {
            m_fovy += (2 * offsetY);
            if (m_fovy >= MAX_FOV)
                m_fovy = MAX_FOV;
            else if (m_fovy <= MIN_FOV)
                m_fovy = MIN_FOV;
            // LOG_DEBUG_CORE("Camera Zoom: fovy: {0}, aspect: {1}", m_fovy, m_aspect);
        }

        // 控制相机加速
        void UpdateAcceleration(bool isAccelerate)
        {
            if (isAccelerate)
            {
                m_acceleration = 10.f;
                m_cur_max_speed = MAX_MOVE_SPEED_SHIFT;
            }
            else
            {
                m_acceleration = 5.f;
                m_cur_max_speed = MAX_MOVE_SPEED;
            }
        }
#pragma endregion

    private:
        static constexpr int MOVEMENT_COUNT = static_cast<int>(CameraMovement::Count);
        static constexpr std::array<glm::vec3, MOVEMENT_COUNT> CameraMovementVectors = {
            glm::vec3(0.0f, 0.0f, 1.0f),  // Forward
            glm::vec3(0.0f, 0.0f, -1.0f), // Backward
            glm::vec3(-1.0f, 0.0f, 0.0f), // Left
            glm::vec3(1.0f, 0.0f, 0.0f),  // Right
            glm::vec3(0.0f, 1.0f, 0.0f),  // Up
            glm::vec3(0.0f, -1.0f, 0.0f)  // Down
        };

        static constexpr float MIN_FOV = 10.f;
        static constexpr float MAX_FOV = 89.f;
        static constexpr float MAX_PITCH = 89.0f;
        static constexpr float MAX_MOVE_SPEED = 10.f;
        static constexpr float MAX_MOVE_SPEED_SHIFT = 20.f;

        CameraMode m_current_mode;
        glm::vec3 m_position;
        glm::vec3 m_world_up;
        glm::vec3 m_up;
        glm::vec3 m_right;
        glm::vec3 m_forward;
        float m_yaw;
        float m_pitch;

        float m_fovx;
        float m_fovy = 90.0;
        float m_aspect = 4 / 3;

        float m_znear = 0.01;
        float m_zfar = 100.0;

        bool m_current_state[MOVEMENT_COUNT];
        float m_mouse_sensity = 0.1f;
        float m_move_speed = 3.f;
        float m_acceleration = 5.f;
        float m_cur_max_speed = MAX_MOVE_SPEED;

        // 根据传入的 pitch和 yaw重新计算成员向量属性
        void updateByYawPitch()
        {
            float x = cos(glm::radians(m_pitch)) * cos(glm::radians(m_yaw));
            float y = sin(glm::radians(m_pitch));
            float z = cos(glm::radians(m_pitch)) * sin(glm::radians(m_yaw));
            m_forward = glm::normalize(glm::vec3(x, y, z));
            m_right = glm::normalize(glm::cross(m_forward, m_world_up));
            m_up = glm::normalize(glm::cross(m_right, m_forward));
            // LOG_DEBUG_CORE("Camera update forward by yaw&pitch to {0}, {1}, {2}", m_forward.x, m_forward.y, m_forward.z);
        }

        void updateByVector()
        {
            m_yaw = glm::degrees(atan2(m_forward.z, m_forward.x));
            m_pitch = glm::degrees(asin(m_forward.y));
            // LOG_DEBUG_CORE("Camera yaw: {0}, pitch: {1}", m_yaw, m_pitch);
        }

        // 动态调整移动速度
        void adjustMoveSpeed(float deltaTime, bool isMoving)
        {
            if (!isMoving)
            {
                m_move_speed = 5.f;
            }
            else
            {
                m_move_speed += m_acceleration * deltaTime;
                // LOG_DEBUG_CORE("Camera is moving! speed from {0} to {1}", m_move_speed - 0.05f * deltaTime, m_move_speed);

                if (m_move_speed > m_cur_max_speed)
                    m_move_speed = m_cur_max_speed;
            }
        }
    };
} // namespace RMEngine
