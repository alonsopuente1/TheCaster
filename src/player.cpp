#include "player.hpp"

#include "castengine/logger.hpp"
#include "castengine/map.hpp"
#include "castengine/world.hpp"
#include "castengine/entitymanager.hpp"
#include "castengine/physicsworld.hpp"

#include "enemy.hpp"

#include <limits>

Player::Player(CastEngine::IWorld &world, CastEngine::RenderingContext &render, CastEngine::Window &window)
    : Entity(world), mCurrentGun(render, window)
{
    GunDef shotgun;

    shotgun.animFilePath[WeaponAnimationType::Idle] = "res/textures/guns/dbshotgun/IDLEING";
    shotgun.animFilePath[WeaponAnimationType::Shoot] = "res/textures/guns/dbshotgun/FIREING";
    shotgun.animFilePath[WeaponAnimationType::Reload] = "res/textures/guns/dbshotgun/RELOADING";
    shotgun.animFilePath[WeaponAnimationType::Walk] = "res/textures/guns/dbshotgun/WALKING";
    
    shotgun.damage = 50;
    shotgun.fireRateMs = 1000;
    shotgun.magSize = 4;
    shotgun.reserves = 20;
    shotgun.texScale = 0.7f;
    shotgun.name = "Shotgun";

    GunDef ak;
    
    ak.animFilePath[WeaponAnimationType::Idle] = "res/textures/guns/aks-74u/Idle";
    ak.animFilePath[WeaponAnimationType::Shoot] = "res/textures/guns/aks-74u/Fire_single";
    ak.animFilePath[WeaponAnimationType::Reload] = "res/textures/guns/aks-74u/reload";

    ak.fireRateMs = 100;
    ak.magSize = 30;
    ak.reserves = 60;
    ak.name = "AKS-74U";
    ak.damage = 20;
    ak.texScale = 2.0f; // frames are rendered as a full-screen-width viewmodel (640x320)

    if(!mCurrentGun.Load(ak))
    {  
        LogMsg(ERROR, "failed to load shotgun");
    }

    EnableController();
}

void Player::TryShoot()
{
    if(!mCurrentGun.TryShoot())
        return;

    const vec3d origin = mPos;
    const vec3d direction = mWorld.GetPlayerDir().Normalised();
    
    CastEngine::PhysicsRayHit wallHit{};
    if(!mWorld.GetPhysicsWorld().RayCast(origin, direction, 1000.f, wallHit))
        return;
    auto [hitEnt, entDist] = mWorld.GetEntityManager().RayCast(origin, direction, wallHit.distance);

    if(CastEngine::IsBaseEntity<Enemy>(hitEnt))
        hitEnt->Destroy();
}

void Player::HandleKeyInput(const SDL_Event &e)
{
    if(e.type != SDL_KEYDOWN && e.type != SDL_KEYUP)
    {
        LogMsg(ERROR, "passed wrong event type to player");
        return;
    }

    if(e.key.repeat != 0)
        return;

    // false if key up, true if down
    bool state = SDL_KEYUP - e.type == 1;

    switch(e.key.keysym.sym)
    {
        case SDLK_r:
            if(state)
                mCurrentGun.BeginReload();
            break;
        case SDLK_w:
            State.forward = state;
            break;
        case SDLK_s:
            State.backward = state;
            break;
        case SDLK_a:
            State.left = state;
            break;
        case SDLK_d:
            State.right = state;
            break;
        case SDLK_LEFT:
            State.lookleft = state;
            break;
        case SDLK_RIGHT:
            State.lookright = state;
            break;
        case SDLK_UP:
            State.lookup = state;
            break;
        case SDLK_DOWN:
            State.lookdown = state;
            break;
        case SDLK_SPACE:
            State.shooting = state;
            break;
        case SDLK_e:
            State.ascend = state;
            break;
        case SDLK_q:
            State.descend = state;
            break;
        case SDLK_j:
            if(state)
                mJumpBuffered = jumpBufferMs;
            break;
    }
}

void Player::Update(float dtMs)
{
    vec3d wish{};
    vec3d forward(mDir.x, 0.f, mDir.z);
    forward.Normalise();
    const vec3d right(forward.CrossProduct(vec3d{0.f, 1.f, 0.f}).Normalised() * -1.f);

    if(State.forward)
        wish += forward;
    if(State.backward)
        wish -= forward;
    if(State.left)
        wish -= right;
    if(State.right)
        wish += right;

    if(State.jump)
        mJumpBuffered = jumpBufferMs;

    if(wish.GetMagnitudeSquared())
        wish.SetMagnitude(mMaxMoveSpeed);

    vec3d vel = mController->GetVelocity();
    const bool grounded = mController->IsOnGround();

    const float control = grounded ? 0.25f : 0.05f;
    vel.x += (wish.x - vel.x) * control;
    vel.z += (wish.z - vel.z) * control;

    if(grounded)
    {
        vel.y = 0.f;
        if(mJumpBuffered > 0.f)
        {
            vel.y = jumpSpeedMs;
            mJumpBuffered = 0.f;
        }
    }
    vel.y -= gravityMs * dtMs;
    mJumpBuffered = std::max(0.f, mJumpBuffered - dtMs);

    if(State.lookleft)
        mDir.RotateAroundAxis(vec3d{0.f, 1.f, 0.f}, -mRotateSpeed * dtMs);    
    if(State.lookright)
        mDir.RotateAroundAxis(vec3d{0.f, 1.f, 0.f}, mRotateSpeed * dtMs);
    const vec3d pitchAxis = vec3d{0.f, 1.f, 0.f}.CrossProduct(mDir).Normalised();
    if(State.lookup)
        mDir.RotateAroundAxis(pitchAxis, -mRotateSpeed * dtMs);
    if(State.lookdown)
        mDir.RotateAroundAxis(pitchAxis, mRotateSpeed * dtMs);

    if(State.shooting)
        TryShoot();

    mController->SetVelocity(vel);
    mController->Update(dtMs);
    SyncFromController();

    mCurrentGun.Update(dtMs);
}

void Player::Draw(CastEngine::RenderingContext& render)
{
    mCurrentGun.Draw(render);
}
