#include "Game.hpp"

int main()
{
    CrossyRoadModel model(12345);
    Game game(model);
    game.Start(true);
    while (game.isRunning())
        game.Update(game.getDeltaClock().restart());
}