#include "Game.hpp"
#include "../ganm/include/NeuralNetwork.h"
#include "../ganm/include/GeneticAlgorithm.h"

int main()
{
    int32_t maxSteps = 400;
    CrossyRoadModel model(1234);

    GA_Config gaConfig;
    GeneticAlgorithm algoritam(gaConfig);

    Candidate best = algoritam.run(model, maxSteps);

    cout << "Number of candidates: " << gaConfig.populationSize << endl;
    cout << "Best candidate fitness: " << best.fitness << endl;

    model.Reset();
    Game game(model);
    game.Start(false);
    while (game.isRunning() && maxSteps--)
    {
        Input nextMove = Input::None;
        if (model.isPlayerAlive())
        {
            vector<float> zrake = model.castRays(32);
            vector<double> ulazi = vector<double>(zrake.begin(), zrake.end());
            nextMove = best.neuralnetwork.forward(ulazi);
        }
        model.Update(0.016f, nextMove);
        game.Update(seconds(0.016f));

        //Sleep between frames for slow motion
        sleep(milliseconds(100));
    }
}