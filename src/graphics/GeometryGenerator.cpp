#include "GeometryGenerator.hpp"
#include "Mesh.hpp"

namespace
{
    constexpr float             PI = 3.14159265359f;
}

namespace engine::graphics
{
    void GeometryGenerator::GenerateSphere
    (
        float                   radius,
        unsigned                stacks,
        unsigned                sectors,
        std::vector<Vertex>&    vertices,
        std::vector<unsigned>&  indices
    )
    {
        for (unsigned i = 0; i <= stacks; ++i)
        {
            float v = (float)i / stacks;
            float phi = PI * (v - 0.5f);

            for (unsigned j = 0; j <= sectors; ++j)
            {
                float u = (float)j / sectors;
                float theta = 2.0f * PI * u;

                glm::vec3 pos;
                pos.x = radius * cos(theta) * cos(phi);
                pos.y = radius * sin(phi);
                pos.z = radius * sin(theta) * cos(phi);

                glm::vec3 normal = glm::normalize(pos);

                Vertex vert;
                vert.pos = pos;
                vert.normal = normal;
                vert.uv = glm::vec2(u, v);

                vertices.push_back(vert);
            }
        }

        for (unsigned i = 0; i < stacks; ++i)
        {
            for (unsigned j = 0; j < sectors; ++j)
            {
                unsigned first = i * (sectors + 1) + j;
                unsigned second = first + sectors + 1;

                indices.push_back(first);
                indices.push_back(second);
                indices.push_back(first + 1);

                indices.push_back(second);
                indices.push_back(second + 1);
                indices.push_back(first + 1);
            }
        }
    }

    void GeometryGenerator::GenerateCircle
    (
        float                       radius,
        unsigned                    segments,
        std::vector<glm::vec3>&     vertices
    )
    {
        for (unsigned i = 0; i < segments; ++i)
        {
            float angle = (2.0f * PI * i) / segments;
            float x = radius * cos(angle);
            float z = radius * sin(angle);
            vertices.push_back(glm::vec3(x, 0.0f, z));
        }
    }

    void GeometryGenerator::GenerateRing
    (
        float                       innerRadius,
        float                       outerRadius,
        unsigned                    segments,
        std::vector<Vertex>&        vertices,
        std::vector<unsigned>&      indices
    )
    {
        // Generate vertices for both sides of the ring (double-sided)
        // UV mapping: U = radial (0=inner, 1=outer), V = angle around ring
        // This matches Saturn ring textures which are horizontal strips (inner to outer)

        // Top side (normal pointing up)
        for (unsigned i = 0; i <= segments; ++i)
        {
            float angle = (2.0f * PI * i) / segments;
            float cosA = cos(angle);
            float sinA = sin(angle);
            float v = (float)i / segments;  // angle mapped to V

            // Inner vertex - U=0 (inner edge of texture)
            Vertex innerVert;
            innerVert.pos = glm::vec3(innerRadius * cosA, 0.0f, innerRadius * sinA);
            innerVert.normal = glm::vec3(0.0f, 1.0f, 0.0f);
            innerVert.uv = glm::vec2(0.0f, v);
            vertices.push_back(innerVert);

            // Outer vertex - U=1 (outer edge of texture)
            Vertex outerVert;
            outerVert.pos = glm::vec3(outerRadius * cosA, 0.0f, outerRadius * sinA);
            outerVert.normal = glm::vec3(0.0f, 1.0f, 0.0f);
            outerVert.uv = glm::vec2(1.0f, v);
            vertices.push_back(outerVert);
        }

        // Bottom side (normal pointing down) - for double-sided rendering
        unsigned bottomOffset = vertices.size();
        for (unsigned i = 0; i <= segments; ++i)
        {
            float angle = (2.0f * PI * i) / segments;
            float cosA = cos(angle);
            float sinA = sin(angle);
            float v = (float)i / segments;

            // Inner vertex - U=0 (inner edge of texture)
            Vertex innerVert;
            innerVert.pos = glm::vec3(innerRadius * cosA, 0.0f, innerRadius * sinA);
            innerVert.normal = glm::vec3(0.0f, -1.0f, 0.0f);
            innerVert.uv = glm::vec2(0.0f, v);
            vertices.push_back(innerVert);

            // Outer vertex - U=1 (outer edge of texture)
            Vertex outerVert;
            outerVert.pos = glm::vec3(outerRadius * cosA, 0.0f, outerRadius * sinA);
            outerVert.normal = glm::vec3(0.0f, -1.0f, 0.0f);
            outerVert.uv = glm::vec2(1.0f, v);
            vertices.push_back(outerVert);
        }

        // Generate indices for top side
        for (unsigned i = 0; i < segments; ++i)
        {
            unsigned inner1 = i * 2;
            unsigned outer1 = i * 2 + 1;
            unsigned inner2 = (i + 1) * 2;
            unsigned outer2 = (i + 1) * 2 + 1;

            // First triangle
            indices.push_back(inner1);
            indices.push_back(outer1);
            indices.push_back(inner2);

            // Second triangle
            indices.push_back(inner2);
            indices.push_back(outer1);
            indices.push_back(outer2);
        }

        // Generate indices for bottom side (reversed winding)
        for (unsigned i = 0; i < segments; ++i)
        {
            unsigned inner1 = bottomOffset + i * 2;
            unsigned outer1 = bottomOffset + i * 2 + 1;
            unsigned inner2 = bottomOffset + (i + 1) * 2;
            unsigned outer2 = bottomOffset + (i + 1) * 2 + 1;

            // First triangle (reversed)
            indices.push_back(inner1);
            indices.push_back(inner2);
            indices.push_back(outer1);

            // Second triangle (reversed)
            indices.push_back(inner2);
            indices.push_back(outer2);
            indices.push_back(outer1);
        }
    }
}
