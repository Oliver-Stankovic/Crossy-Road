#pragma once
#include <vector>
#include <cstdint>

#include "ActivationFuncs.h"

using namespace std;

struct NN_Config
{
    vector<size_t> architecture = {32, 16, 5};
    uint32_t seed               = 42;
    double lowerInit            = 0.0;
    double upperInit            = 1.0;
    function<double(double)> activationFunction = Sigmoid;
};

struct GA_Config
{
    size_t populationSize       = 100;  // individuals per generation
    size_t generations          = 500;   // how long to evolve
    size_t tournamentSize       = 20;    // selection pressure (bigger = greedier)
    size_t eliteCount           = 25;    // best individuals copied unchanged
    double crossoverRate        = 0.9;  // probability a pair is recombined
    double mutationRate         = 0.15;  // probability PER GENE of mutating
    double mutationSigma        = 0.2; // mutation step as a percentage of current value
    uint32_t seed               = 42;   // RNG seed (reproducibility)
    size_t reportEvery          = 10;   // print stats every N generations
    vector<uint32_t> levelSeeds = {1, 2, 3, 4, 5, 6, 7};
    
};


