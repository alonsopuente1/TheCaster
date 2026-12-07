#include "enemy.hpp"

#include "castengine/world.hpp"
#include "castengine/sdl/sdltexture.hpp"
#include "castengine/vec2d.hpp"
#include "castengine/sdl/sdlrenderer.hpp"
#include "castengine/logger.hpp"

void Enemy::Think()
{
    if(mTimer >= 5000)
    {
        mTimer = 0;

        const vec3d playerPos = mWorld.GetPlayerPos();
        Node destNode = { static_cast<int>(playerPos.x), static_cast<int>(playerPos.z),
                  -1, -1, 0.0f, 0.0f, 0.0f };

        mAI.SetDestination(destNode, mWorld.GetMap());
    }
}

void Enemy::Update(float dtMs)
{
    mTimer += dtMs;

    Think();

    vec3d targetPos = mAI.GetCurrentTarget();
    vec3d toTarget = targetPos - mPos;
    toTarget.y = 0.f;
    vec3d desiredVel = toTarget.Normalised() * mMaxSpeed;

    mVel = desiredVel;
    mVel += mAcc * dtMs;
    if(mVel.GetMagnitude() > mMaxSpeed)
        mVel.SetMagnitude(mMaxSpeed);

    AttemptMove(mPos + (mVel * dtMs));

    mDir += 0.01f * dtMs;
    while(mDir > M_PI * 2.f)
        mDir -= M_PI * 2.f;
}
