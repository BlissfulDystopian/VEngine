#pragma once

#ifdef __APPLE__
#define GL_SILENCE_DEPRECATION
#endif

#include <string>

struct GLFWwindow;

namespace engine::app
{
    class Window
    {
    private:
        GLFWwindow*             m_Handle;
        int                     m_Width;
        int                     m_Height;
        std::string             m_Title;

    public:
                                Window
                                (
                                    const std::string& title, 
                                    int width, 
                                    int height
                                );
                                ~Window();

        bool                    Init();
        bool                    ShouldClose() const;
        void                    SwapBuffers();
        void                    PollEvents();
        void                    Close();

        GLFWwindow*             GetHandle() const { return m_Handle; }
        int                     GetWidth() const { return m_Width; }
        int                     GetHeight() const { return m_Height; }
        float                   GetAspectRatio() const { return (float)m_Width / (float)m_Height; }

        void                    SetSize(int width, int height);
    };
}
