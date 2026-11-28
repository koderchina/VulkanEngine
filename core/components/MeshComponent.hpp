#pragma once

#include "Component.hpp"
#include "Mesh.hpp"
#include "Material.hpp"

#include <memory>
#include <vector>

namespace Engine
{
    /// Draws a Mesh with one Material per submesh slot. Data only: SolidRenderSystem records the draw calls.
    class MeshComponent : public Component
    {
    public:
        std::shared_ptr<Mesh> mesh;
        std::vector<std::shared_ptr<Material>> materials; // indexed by Mesh::Submesh::materialSlot
    };
}
