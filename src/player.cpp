#include "player.hpp"

#include "castengine/logger.hpp"
#include "castengine/map.hpp"
#include "castengine/world.hpp"
#include "castengine/entitymanager.hpp"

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
    ak.texScale = 0.8f;

    if(!mCurrentGun.Load(ak))
    {  
        LogMsg(ERROR, "failed to load shotgun");
    }



}

void Player::TryShoot()
{
    if(!mCurrentGun.TryShoot())
        return;

    const vec3d origin = mPos;
    const vec3d direction = mWorld.GetPlayerDir().Normalised();
    CastEngine::Map::RayHit wallHit;
    const float maxDistance = mWorld.GetMap().RayCast(origin, direction, wallHit)
        ? wallHit.distance : std::numeric_limits<float>::max();
    auto [hitEnt, entDist] = mWorld.GetEntityManager().RayCast(origin, direction, maxDistance);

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
    }
}

void Player::Update(float dtMs)
{
    vec3d newAcc{};
    const vec3d forward(mDir);
    const vec3d right(mDir.CrossProduct(vec3d{0.f, 1.f, 0.f}).Normalised() * -1.f);

    if(State.forward)
        newAcc += forward;
    if(State.backward)
        newAcc -= forward;

    if(State.left)
        newAcc -= right;
    if(State.right)
        newAcc += right;
    if(State.ascend)
        newAcc.y += 1.f;
    if(State.descend)
        newAcc.y -= 1.f;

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

    // if player not moving apply friction
    if(!newAcc.GetMagnitude())
        newAcc = mVel * -0.005f;
    else
        newAcc.SetMagnitude(0.00005f);

    // update velocity
    mVel += newAcc * dtMs;

    // clamp velocity magnitude
    if(mVel.GetMagnitude() > mMaxMoveSpeed)
        mVel.SetMagnitude(mMaxMoveSpeed);
    else if(mVel.GetMagnitude() < 0.000001f)
        mVel = vec3d{};

    vec3d newPos = mPos + (mVel * dtMs);

    AttemptMove(newPos);

    mCurrentGun.Update(dtMs);
}

void Player::Draw(CastEngine::RenderingContext& render)
{
    mCurrentGun.Draw(render);
}
