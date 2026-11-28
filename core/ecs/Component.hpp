#pragma once

namespace Engine
{
    class Entity; // Forward declaration

    /// Base class for all components. Components are plain data; render systems record the Vulkan commands.
    class Component
    {
    public:
        virtual ~Component() = default;

        /// Called by Entity::addComponent right after setOwner(), so `owner` is valid here.
        virtual void initialize() {}
        virtual void update(float /*deltaTime*/) {}

        void setOwner(Entity* entity) { owner = entity; }
        Entity* getOwner() const { return owner; }

    protected:
        Entity* owner = nullptr;
    };
}
