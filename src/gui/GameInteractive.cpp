#include "Game.hpp"

int main()
{
    CrossyRoadModel model(1234);
    Game game(model);
    game.Start(true);
    while (game.isRunning())
        game.Update(game.getDeltaClock().restart());
}