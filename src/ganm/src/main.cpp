#include <iostream>
#include <random>

#include "NeuralNetwork.h"
#include "GeneticAlgorithm.h"
#include "../../model/Model.hpp"

using namespace std;

int main() {
    GA_Config gaconfig;
    GeneticAlgorithm algoritam(gaconfig);

    const int maxKoraka = 100;

    Candidate najbolji = algoritam.run(/*gaconfig.levelSeeds,*/ maxKoraka);

    cout << "Number of candidates: " << gaconfig.populationSize << '\n';
    cout << "Best candidate fitness: " << najbolji.fitness << '\n';

    bool params;
    cout << "Print best candidate parameters? 0/1" << endl;
    cin >> params;
    if (params){
        najbolji.neuralNetwork.outputParameters();
    }
    

}