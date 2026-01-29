#pragma once
#include "../gl/Shader.hpp"
#include "../gl/Texture.hpp"

namespace engine::graphics
{
    struct Material
    {
        Shader*             shader      {nullptr};
        Texture*            diffuse     {nullptr};
        Texture*            specular    {nullptr};
        Texture*            emission    {nullptr};
        float               shininess   {32.0f};

        void                Bind() const;
    };
}