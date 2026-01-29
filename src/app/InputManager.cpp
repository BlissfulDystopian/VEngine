#include "InputManager.hpp"
#include "Window.hpp"
#include "../graphics/Camera.hpp"
#include <GLFW/glfw3.h>

namespace engine::app
{
    // Static instance
    InputManager* InputManager::s_Instance = nullptr;

    InputManager::InputManager(): 
        m_Window                (nullptr), 
        m_Camera                (nullptr), 
        m_LeftMousePressed      (false), 
        m_LastX                 (0.0), 
        m_LastY                 (0.0)
    {
        s_Instance = this;
    }

    void InputManager::Init(Window* window, graphics::Camera* camera)
    {
        m_Window = window;
        m_Camera = camera;

        GLFWwindow* handle = window->GetHandle();

        glfwSetFramebufferSizeCallback(handle, FramebufferSizeCallback);
        glfwSetMouseButtonCallback(handle, MouseButtonCallback);
        glfwSetCursorPosCallback(handle, CursorPositionCallback);
        glfwSetKeyCallback(handle, KeyCallback);
    }

    void InputManager::ProcessInput()
    {
        GLFWwindow* handle = m_Window->GetHandle();

        if (glfwGetKey(handle, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        {
            m_Window->Close();
        }
    }

    void InputManager::FramebufferSizeCallback(GLFWwindow* window, int width, int height)
    {
        if (s_Instance && s_Instance->m_Window)
        {
            s_Instance->m_Window->SetSize(width, height);

            if (s_Instance->m_Camera)
            {
                s_Instance->m_Camera->SetAspectRatio((float)width / (float)height);
            }
        }
    }

    void InputManager::MouseButtonCallback(GLFWwindow* window, int button, int action, int mods)
    {
        if (!s_Instance) return;

        if (button == GLFW_MOUSE_BUTTON_LEFT)
        {
            if (action == GLFW_PRESS)
            {
                s_Instance->m_LeftMousePressed = true;
                glfwGetCursorPos(window, &s_Instance->m_LastX, &s_Instance->m_LastY);
            }
            else if (action == GLFW_RELEASE)
            {
                s_Instance->m_LeftMousePressed = false;
            }
        }
    }

    void InputManager::CursorPositionCallback(GLFWwindow* window, double xpos, double ypos)
    {
        if (!s_Instance || !s_Instance->m_LeftMousePressed || !s_Instance->m_Camera)
            return;

        float dx = static_cast<float>(xpos - s_Instance->m_LastX);
        float dy = static_cast<float>(ypos - s_Instance->m_LastY);

        s_Instance->m_LastX = xpos;
        s_Instance->m_LastY = ypos;

        s_Instance->m_Camera->ProcessMouseDrag(dx, dy);
    }

    void InputManager::KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods)
    {
        // can be extended for additional key handling
    }
}
