#pragma once

#include "Entity.hpp"

#include <vector>
#include <memory>

namespace Engine
{
    class Scene
    {
    public:
        std::vector<std::unique_ptr<Entity>>& getEntities(); // smth like this...
    private:
        std::vector<std::unique_ptr<Entity>> entities; 
    };
} // namespace Engine

