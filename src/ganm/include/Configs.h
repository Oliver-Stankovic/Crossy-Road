#pragma once
#include <vector>
#include <cstdint>

using namespace std;

struct NN_Config
{
    vector<size_t> architecture = {48, 6, 6, 6, 5};
    uint32_t seed               = 42;
    double lowerInit            = 0.0;
    double upperInit            = 1.0;
};

struct GA_Config
{
    size_t populationSize       = 2000;  // individuals per generation
    size_t generations          = 999999;   // how long to evolve
    size_t tournamentSize       = 40;    // selection pressure (bigger = greedier)
    size_t eliteCount           = 60;    // best individuals copied unchanged
    double crossoverRate        = 0.95;  // probability a pair is recombined
    double mutationRate         = 0.1;  // probability PER GENE of mutating
    double mutationSigma        = 0.1; // mutation step as a percentage of current value
    uint32_t seed               = 42;   // RNG seed (reproducibility)
    size_t reportEvery          = 1;   // print stats every N generations
    vector<uint32_t> levelSeeds = {1, 2, 3, 4, 5, 6, 7};
    
    //
    // vector<vector<double>> input = {
    //     {0.0, 0.0, 0.0},
    //     {1.0, 0.0, 2.0},
    //     {2.0, 1.0, -4.0},
    //     {-1.0, -2.0, 6.0},
    //     {3.0, 2.0, 1.0}
    // };
    
    // vector<vector<double>> target = {{0.0, 0.0}, {4.0, 0.0}, {-3.0, 0.0}, {10.0, -4.0}, {1.0, 5.5}};
};


