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
        /**
         * @brief Per-frame hook; override it for behaviour that changes the component or its owner over time.
         *
         * Called by Entity::update() (which Scene::update() calls) while the owner is active.
         * @param deltaTime Frame time in seconds.
         */
        virtual void update(float /*deltaTime*/) {}

        /// Sets the entity this component belongs to; Entity::addComponent() calls it, so users normally do not.
        void setOwner(Entity* entity) { owner = entity; }
        /// @return The entity this component belongs to (nullptr before it is attached).
        Entity* getOwner() const { return owner; }

    protected:
        Entity* owner = nullptr;
    };
}
