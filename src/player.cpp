#include "player.hpp"

#include "castengine/logger.hpp"
#include "castengine/map.hpp"
#include "castengine/world.hpp"
#include "castengine/entitymanager.hpp"

#include "enemy.hpp"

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

    vec2d origin = mPos;
    vec2d dir = GetDir();

    CastEngine::Map::RayCastDesc desc;
    mWorld.GetMap().WallRayCast(origin, dir, desc);

    auto [hitEnt, entDist] = mWorld.GetEntityManager().RayCast(origin, dir, desc.perpWallDist);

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
        case SDLK_SPACE:
            State.shooting = state;
            break;
    }
}

void Player::Update(float dtMs)
{
    vec2d newAcc(0.0f);
    vec2d viewDir = vec2d::AngToVec(mViewAngle);

    if(State.forward)
        newAcc += viewDir;
    if(State.backward)
        newAcc -= viewDir;

    if(State.left)
        newAcc -= viewDir.GetPerpendicular();
    if(State.right)
        newAcc += viewDir.GetPerpendicular();

    if(State.lookleft)
        mViewAngle += mRotateSpeed * dtMs;
    if(State.lookright)
        mViewAngle -= mRotateSpeed * dtMs;
        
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
        mVel = vec2d(0.0f);

    vec2d newPos = mPos + (mVel * dtMs);

    AttemptMove(newPos);

    mCurrentGun.Update(dtMs);
}

void Player::Draw(CastEngine::RenderingContext& render)
{
    mCurrentGun.Draw(render);
}
