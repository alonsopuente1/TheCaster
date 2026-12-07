#include "ammopickup.hpp"

#include "castengine/renderingcontext.hpp"

#include "player.hpp"

AmmoPickup::AmmoPickup(CastEngine::IWorld &world, CastEngine::ITexture *texture) : CastEngine::SpriteEntity(world)
{
    SetTexture(texture);
    SetScale(0.5f);
}

void AmmoPickup::Update(float dtMs)
{
    (void)dtMs;
}

void AmmoPickup::Draw(CastEngine::RenderingContext &render)
{
    render.RenderSprite(GetTexture(), mPos, GetScale());
}

void AmmoPickup::OnCollision(Entity &other)
{
    Player* targetPlayer = dynamic_cast<Player*>(&other);

    if(!targetPlayer)
        return;

    Gun& playerGun = targetPlayer->GetGun();

    playerGun.AddAmmo(mAmmo);

    mAlive = false;
}
