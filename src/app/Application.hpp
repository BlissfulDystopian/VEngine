#pragma once

#include <string>
#include <memory>
#include "Window.hpp"
#include "InputManager.hpp"
#include "../graphics/Renderer.hpp"

namespace engine::core { class Scene; }

namespace engine::app
{
    class Application
    {
        Window                      m_Window;
        InputManager                m_Input;
        graphics::Renderer          m_Renderer;
        core::Scene*                m_Scene;

        float                       m_DeltaTime;
        float                       m_LastFrame;

        double                      m_LastFPSTime;
        unsigned                    m_FrameCount;

        void                        UpdateFPS();

    public:
                                    Application
                                    (
                                        const std::string& title, 
                                        int width, 
                                        int height
                                    );
                                    ~Application();

        bool                        Init();
        void                        SetScene(core::Scene* scene);
        void                        Run();
    };
}
