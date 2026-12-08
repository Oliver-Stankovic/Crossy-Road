#include "Game.hpp"
#include "../ganm/include/NeuralNetwork.h"
#include "../ganm/include/GeneticAlgorithm.h"

int main()
{
    int32_t maxSteps = 10;

    GA_Config gaConfig;
    GeneticAlgorithm algoritam(gaConfig);

    Candidate best = algoritam.run(12345, maxSteps);

    cout << "Number of candidates: " << gaConfig.populationSize << endl;
    cout << "Best candidate fitness: " << best.fitness << endl;

    cout << "Ready?" << endl;
    cin.get();

    int32_t counter = 0;
    CrossyRoadModel model(12345);
    Game game(model);
    game.Start(false);
    while (game.isRunning() && counter < maxSteps + model.getPlayerScore() * 10)
    {
        Input nextMove = Input::None;
        if (model.isPlayerAlive())
        {
            vector<float> zrake = model.castRays(32);
            vector<double> ulazi = vector<double>(zrake.begin(), zrake.end());
            nextMove = best.neuralNetwork.forward(ulazi);
        }
        model.Update(0.016f, nextMove);
        game.Update(seconds(0.016f));

        //Sleep between frames for slow motion
        sleep(milliseconds(100));
        counter++;
    }
}