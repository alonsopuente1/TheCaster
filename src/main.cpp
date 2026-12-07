#include "castengine/game.hpp"

#include "mainmenuscene.hpp"

int main(int argc, char** argv)
{
    (void)argc;
    (void)argv;

    CastEngine::Game game;
    
    game.SetTitle("The Caster");

    game.ChangeScene<MainMenuScene>();

    game.Run();

    return 0;
}