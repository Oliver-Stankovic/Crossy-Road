#include <iostream>
#include <random>

#include "NeuralNetwork.h"
#include "GeneticAlgorithm.h"
#include "../../model/Model.hpp"

using namespace std;

int main() {

    // NN_Config postavkeIgre;
    // postavkeIgre.architecture = {32, 6, 5};

    // NeuralNetwork mrezaZaIgru(postavkeIgre);
    CrossyRoadModel model(1234);

    GA_Config gaconfig;
    GeneticAlgorithm algoritam(gaconfig);

    const int maxKoraka = 100;

    Candidate najbolji = algoritam.run(gaconfig.levelSeeds, maxKoraka);

    cout << "Number of candidates: " << gaconfig.populationSize << '\n';
    cout << "Best candidate fitness: " << najbolji.fitness << '\n';

    najbolji.neuralNetwork.outputParameters();

}