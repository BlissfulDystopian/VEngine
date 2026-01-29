#pragma once
#include <vector>
#include "Camera.hpp"

namespace engine::scene
{
    class Renderable;
    class OrbitalLine;
}

namespace engine::graphics
{
    class Renderer
    {
    public:
        void                    Draw
                                (
                                    const std::vector<scene::Renderable*>& objects,
                                    const Camera& camera
                                );
        void                    Draw
                                (
                                    const std::vector<scene::OrbitalLine*>& orbitalLines,
                                    const Camera& camera
                                );
    };
}