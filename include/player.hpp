#pragma once

#include "castengine/vec2d.hpp"
#include "castengine/entity.hpp"
#include "castengine/camera.hpp"
#include "castengine/physicsworld.hpp"

#include <SDL2/SDL.h>

#include "gun.hpp"

class Player : public CastEngine::Entity
{

private:
    
    float mMaxMoveSpeed;
        
    // rotate speed of key presses
    float mRotateSpeed;


    static constexpr float jumpSpeedMs = 0.00395f; // speed needed to jump 0.6 units high
    static constexpr float jumpBufferMs = 100.f;
    float mJumpBuffered = 0.f;
    
    /// @brief stores the state of the player
    struct 
    {
        bool forward : 1;
        bool backward : 1;
        bool left : 1;
        bool right : 1;
        bool lookleft : 1;
        bool lookright : 1;
        bool lookup : 1;
        bool lookdown : 1;
        bool shooting : 1;
        bool ascend : 1;
        bool descend : 1;
        bool jump : 1;
    } State{};

    Gun mCurrentGun;
    
public:

    static constexpr float gravityMs = CastEngine::PhysicsWorld::gravity * 1e-6f;
    
    Player(CastEngine::IWorld& world, CastEngine::RenderingContext& render, CastEngine::Window& window);

    inline void SetRotateSpeed(const float& newSpeed) { mRotateSpeed = newSpeed; }
    inline void SetMaxSpeed(const float& maxSpeed) { mMaxMoveSpeed = maxSpeed; }

    void TryShoot();
    inline Gun& GetGun() { return mCurrentGun; }

    void HandleKeyInput(const SDL_Event& e);
    void Update(float dtMs) override;
    void Draw(CastEngine::RenderingContext& render) override;
};
