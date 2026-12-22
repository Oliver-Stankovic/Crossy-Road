#pragma once
#include <vector>
#include <cstdint>

#include "ActivationFuncs.h"

using namespace std;

struct NN_Config
{
    vector<size_t> architecture = {48, 12, 8, 6, 5};
    uint32_t seed               = 42;
    double lowerInit            = 0.0;
    double upperInit            = 1.0;
    function<double(double)> activationFunction = ReLU;
};

struct GA_Config
{
    size_t populationSize       = 100;  // individuals per generation
    size_t generations          = 1000;   // how long to evolve
    size_t tournamentSize       = 40;    // selection pressure (bigger = greedier)
    size_t eliteCount           = 60;    // best individuals copied unchanged
    double crossoverRate        = 0.85;  // probability a pair is recombined
    double mutationRate         = 0.35;  // probability PER GENE of mutating
    double mutationSigma        = 0.25; // mutation step as a percentage of current value
    uint32_t seed               = 42;   // RNG seed (reproducibility)
    size_t reportEvery          = 10;   // print stats every N generations
    //vector<uint32_t> levelSeeds = {1, 2, 3, 4, 5, 6, 7};
    uint32_t seedsNumber = 5;
    uint32_t changeSeeds = 50; // number of seeds to generate for each generation

};


