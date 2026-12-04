#pragma once

#include "castengine/hudelement.hpp"

#include <SDL2/SDL_ttf.h>
#include <vector>

namespace CastEngine
{
    class RenderingContext;
    class Window;
    class EntityManager;
    class Map;
}

class Player;
class HUD
{

private:

    CastEngine::HUDElement mAmmo;
    CastEngine::HUDElement mHealth;
    CastEngine::HUDElement mScore;

    CastEngine::RenderingContext& mParentRender;
    CastEngine::Window& mWindow;
    const CastEngine::EntityManager* mEntityManager = nullptr;
    const CastEngine::Map* mMap = nullptr;
        
    void UpdatePlayerInfo(Player& player);
    void UpdateMinimap(const CastEngine::EntityManager& entManager, const CastEngine::Map& map);
    
    void DrawMinimap();

public:
    
    HUD(CastEngine::Window& window, CastEngine::RenderingContext& rend)
        : mAmmo(rend), mHealth(rend), mScore(rend), mParentRender(rend), mWindow(window) {}
    ~HUD() { mAmmo.Destroy(); mHealth.Destroy(); mScore.Destroy(); }
    
    void Init(TTF_Font* font);
    void Update(CastEngine::EntityManager& entManager, const CastEngine::Map& map);
    void Draw();

};
