#include "Application.hpp"
#include "../core/Scene.hpp"
#include "../graphics/Camera.hpp"
#include "../include/glad/glad.h"
#include <GLFW/glfw3.h>
#include <iostream>

namespace engine::app
{
    Application::Application(const std::string& title, int width, int height): 
        m_Window        (title, width, height), 
        m_Scene         (nullptr), 
        m_DeltaTime     (0.0f), 
        m_LastFrame     (0.0f), 
        m_LastFPSTime   (0.0), 
        m_FrameCount    (0)
    {
    }

    Application::~Application()
    {
        delete m_Scene;
    }

    bool Application::Init()
    {
        if (!m_Window.Init())
        {
            return false;
        }

        return true;
    }

    void Application::SetScene(core::Scene* scene)
    {
        // Clean up old scene
        delete m_Scene;

        m_Scene = scene;

        if (m_Scene)
        {
            // Setup the scene
            m_Scene->Setup();

            // Initialize input with scene's camera
            m_Input.Init(&m_Window, m_Scene->GetCamera());
        }
    }

    void Application::Run()
    {
        if (!m_Scene)
        {
            std::cerr << "ERROR::APPLICATION - No scene set!" << std::endl;
            return;
        }

        std::cout << "Controls:\n"
                  << "- Hold LEFT MOUSE and drag to orbit camera\n"
                  << "- ESC to close\n" << std::endl;

        // main loop
        while (!m_Window.ShouldClose())
        {
            float currentFrame = static_cast<float>(glfwGetTime());
            m_DeltaTime = currentFrame - m_LastFrame;
            m_LastFrame = currentFrame;

            UpdateFPS();

            m_Input.ProcessInput();

            glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            m_Scene->Update(m_DeltaTime);
            m_Scene->Render(m_Renderer);

            m_Window.SwapBuffers();
            m_Window.PollEvents();
        }
    }

    void Application::UpdateFPS()
    {
        double currentTime = glfwGetTime();
        ++m_FrameCount;

        if (currentTime - m_LastFPSTime >= 1.0)
        {
            double fps = m_FrameCount / (currentTime - m_LastFPSTime);
            std::string title = "Solar System - VEngine | FPS: " + std::to_string((int)fps);
            glfwSetWindowTitle(m_Window.GetHandle(), title.c_str());

            m_FrameCount = 0;
            m_LastFPSTime = currentTime;
        }
    }
}
