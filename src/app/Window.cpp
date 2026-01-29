#include "Window.hpp"
#include "../include/glad/glad.h"
#include <GLFW/glfw3.h>
#include <iostream>

namespace engine::app
{
    Window::Window(const std::string& title, int width, int height): 
        m_Handle        (nullptr), 
        m_Width         (width), 
        m_Height        (height), 
        m_Title         (title)
    {
        // ...
    }

    Window::~Window()
    {
        if (m_Handle)
        {
            glfwDestroyWindow(m_Handle);
        }
        glfwTerminate();
    }

    bool Window::Init()
    {
        // Initialize GLFW
        if (!glfwInit())
        {
            std::cerr << "ERROR::GLFW - Failed to Initialize GLFW!" << std::endl;
            return false;
        }

        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    #ifdef __APPLE__
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    #endif

        m_Handle = glfwCreateWindow(m_Width, m_Height, m_Title.c_str(), nullptr, nullptr);
        if (!m_Handle)
        {
            std::cerr << "ERROR::GLFW::WINDOW - Failed to create window!" << std::endl;
            glfwTerminate();
            return false;
        }

        glfwMakeContextCurrent(m_Handle);

        // load GLAD
        if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
        {
            std::cerr << "ERROR::GLAD - Failed to initialize GLAD!" << std::endl;
            return false;
        }

        glEnable(GL_DEPTH_TEST);

        return true;
    }

    bool Window::ShouldClose() const
    {
        return glfwWindowShouldClose(m_Handle);
    }

    void Window::SwapBuffers()
    {
        glfwSwapBuffers(m_Handle);
    }

    void Window::PollEvents()
    {
        glfwPollEvents();
    }

    void Window::Close()
    {
        glfwSetWindowShouldClose(m_Handle, true);
    }

    void Window::SetSize(int width, int height)
    {
        m_Width = width;
        m_Height = height;
        glViewport(0, 0, width, height);
    }
}
