#pragma once

struct GLFWwindow;

namespace engine::graphics { class Camera; }

namespace engine::app
{
    class Window;

    class InputManager
    {
        Window*                     m_Window;
        graphics::Camera*           m_Camera;

        bool                        m_LeftMousePressed;
        double                      m_LastX;
        double                      m_LastY;

        // static instance for GLFW callbacks (singleton)
        static InputManager*        s_Instance;

        // GLFW callback functions
        static void                 FramebufferSizeCallback(GLFWwindow* window, int width, int height);
        static void                 MouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
        static void                 CursorPositionCallback(GLFWwindow* window, double xpos, double ypos);
        static void                 KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);

    public:
                                    InputManager();
                                    ~InputManager() = default;

        void                        Init(Window* window, graphics::Camera* camera);
        void                        ProcessInput();

        void                        SetCamera(graphics::Camera* camera) { m_Camera = camera; }
    };
}
