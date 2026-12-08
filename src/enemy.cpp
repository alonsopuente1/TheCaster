#include "enemy.hpp"

#include "castengine/world.hpp"
#include "castengine/vec2d.hpp"
#include "player.hpp"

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
    vec3d vel = toTarget.GetMagnitude() > 0.01f ? toTarget.Normalised() * mMaxSpeed : vec3d{};
    
    vel.y = mController->IsOnGround() ? 0.f : mController->GetVelocity().y;
    vel.y -= Player::gravityMs * dtMs;

    mController->SetVelocity(vel);
    mController->Update(dtMs);
    SyncFromController();
}
