#pragma once

#include <vector>
#include <glm/glm.hpp>

struct Vertex;

namespace engine::graphics
{
    class GeometryGenerator
    {
    public:
        static void         GenerateSphere
                            (
                                float                       radius,
                                unsigned                    stacks,
                                unsigned                    sectors,
                                std::vector<Vertex>&        vertices,
                                std::vector<unsigned>&      indices
                            );
        static void         GenerateCircle
                            (
                                float                       radius,
                                unsigned                    segments,
                                std::vector<glm::vec3>&     vertices
                            );
        static void         GenerateRing
                            (
                                float                       innerRadius,
                                float                       outerRadius,
                                unsigned                    segments,
                                std::vector<Vertex>&        vertices,
                                std::vector<unsigned>&      indices
                            );
    };
}
