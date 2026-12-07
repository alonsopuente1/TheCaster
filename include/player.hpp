#pragma once

#include "castengine/vec2d.hpp"
#include "castengine/entity.hpp"
#include "castengine/camera.hpp"

#include <SDL2/SDL.h>

#include "gun.hpp"

class Player : public CastEngine::Entity
{

private:

    float mMaxMoveSpeed;
        
    // rotate speed of key presses
    float mRotateSpeed;

    float mViewAngle = 0.0f;

    /// @brief stores the state of the player
    struct 
    {
        bool forward : 1;
        bool backward : 1;
        bool left : 1;
        bool right : 1;
        bool lookleft : 1;
        bool lookright : 1;
        bool shooting : 1;
        bool ascend : 1;
        bool descend : 1;
    } State{};

    Gun mCurrentGun;

public:

    Player(CastEngine::IWorld& world, CastEngine::RenderingContext& render, CastEngine::Window& window);

    inline void SetRotateSpeed(const float& newSpeed) { mRotateSpeed = newSpeed; }
    inline void SetMaxSpeed(const float& maxSpeed) { mMaxMoveSpeed = maxSpeed; }

    inline vec2d GetDir() const { return vec2d::AngToVec(mViewAngle); }
        
    void TryShoot();
    inline Gun& GetGun() { return mCurrentGun; }

    void HandleKeyInput(const SDL_Event& e);
    void Update(float dtMs) override;
    void Draw(CastEngine::RenderingContext& render) override;
};
