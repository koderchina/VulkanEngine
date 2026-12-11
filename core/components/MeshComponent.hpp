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
        /// Geometry to draw (shared between entities that use the same mesh).
        std::shared_ptr<Mesh> mesh;
        /// One material per material slot of `mesh`, indexed by Mesh::Submesh::materialSlot.
        std::vector<std::shared_ptr<Material>> materials;
    };
}
