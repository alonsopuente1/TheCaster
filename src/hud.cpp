#include "hud.hpp"

#include "castengine/rendering_context.hpp"
#include "castengine/window.hpp"
#include "castengine/entitymanager.hpp"
#include "castengine/logger.hpp"
#include "castengine/map.hpp"

#include "gun.hpp"
#include "player.hpp"
#include "enemy.hpp"

#include <algorithm>

void HUD::Init(TTF_Font *font)
{
    mAmmo.Init(font);
    mHealth.Init(font);
    mScore.Init(font);
}

void HUD::UpdatePlayerInfo(Player& player)
{
    std::string newAmmoText;
    std::string newHealthText;
    std::string newScoreText;

    const Gun& playerGun = player.GetGun();

    newAmmoText = playerGun.GetName() + " " + std::to_string(playerGun.GetAmmo()) + "/" + std::to_string(playerGun.GetReserves());
    newHealthText = "Health: 100";
    newScoreText = "Score: 0";

    mAmmo.Update(newAmmoText);
    mHealth.Update(newHealthText);
    mScore.Update(newScoreText);
}

void HUD::UpdateMinimap(const CastEngine::EntityManager& entManager, const CastEngine::Map& map)
{
    mEntityManager = &entManager;
    mMap = &map;
}

void HUD::Update(CastEngine::EntityManager& entManager, const CastEngine::Map& map)
{
    UpdateMinimap(entManager, map);
    Player* player = nullptr;

    for(const auto& ent : entManager.GetEntities())
    {
        player = dynamic_cast<Player*>(ent.get());
        if(player)
            UpdatePlayerInfo(*player);
    }
        
}

void HUD::DrawMinimap()
{
    if(!mEntityManager || !mMap || mMap->GetWidth() <= 0 || mMap->GetHeight() <= 0)
        return;

    SDL_Rect minimapRect = {
        mWindow.GetWidth() / 20,
        mWindow.GetHeight() / 20,
        mWindow.GetWidth() / 10,
        mWindow.GetHeight() / 10
    };

    mParentRender.RenderFilledRect(minimapRect, {0, 0, 0, 255});

    const int mapWidth = mMap->GetWidth();
    const int mapHeight = mMap->GetHeight();
    for(int y = 0; y < mapHeight; ++y)
    {
        for(int x = 0; x < mapWidth; ++x)
        {
            if((*mMap)[y * mapWidth + x] == 0)
                continue;

            SDL_Rect cellRect = {
                minimapRect.x + x * minimapRect.w / mapWidth,
                minimapRect.y + y * minimapRect.h / mapHeight,
                (x + 1) * minimapRect.w / mapWidth - x * minimapRect.w / mapWidth,
                (y + 1) * minimapRect.h / mapHeight - y * minimapRect.h / mapHeight
            };
            mParentRender.RenderFilledRect(cellRect, {0, 0, 255, 255});
        }
    }

    const float scaleX = static_cast<float>(minimapRect.w) / mapWidth;
    const float scaleY = static_cast<float>(minimapRect.h) / mapHeight;
    for(const auto& entity : mEntityManager->GetEntities())
    {
        if(!entity->IsAlive())
            continue;

        SDL_Point center = {
            minimapRect.x + static_cast<int>(entity->GetPos().x * scaleX),
            minimapRect.y + static_cast<int>(entity->GetPos().y * scaleY)
        };
        const float radius = std::max(1.0f, entity->GetRadius() * std::min(scaleX, scaleY));
        const SDL_Color colour = dynamic_cast<Player*>(entity.get())
            ? SDL_Color{0, 255, 0, 255}
            : SDL_Color{255, 0, 0, 255};
        mParentRender.RenderFillCircle(center, radius, colour);
    }
}

void HUD::Draw()
{
    int windowW = mWindow.GetWidth();
    int windowH = mWindow.GetHeight();

    int textHeight = windowH / 10;
    int textWidth = windowW / 10;
        
    mAmmo.Draw({
        windowW - textWidth,
        windowH - textHeight,
        textWidth,
        textHeight
    });

    mScore.Draw({
        windowW - textWidth,
        windowH - textHeight * 2,
        textWidth,
        textHeight
    });

    mHealth.Draw({
        windowW - textWidth,
        windowH - textHeight * 3,
        textWidth,
        textHeight
    });

    DrawMinimap();
}
