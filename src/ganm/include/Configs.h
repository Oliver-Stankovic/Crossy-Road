#pragma once
#include <vector>
#include <cstdint>

using namespace std;

struct NN_Config
{
    vector<size_t> architecture = {32, 8, 5};
    uint32_t seed               = 42;
    double lowerInit            = 0.0;
    double upperInit            = 10.0;
};

struct GA_Config
{
    size_t populationSize       = 10000;  // individuals per generation
    size_t generations          = 150;   // how long to evolve
    size_t tournamentSize       = 200;    // selection pressure (bigger = greedier)
    size_t eliteCount           = 300;    // best individuals copied unchanged
    double crossoverRate        = 0.95;  // probability a pair is recombined
    double mutationRate         = 0.1;  // probability PER GENE of mutating
    double mutationSigma        = 0.1; // mutation step as a percentage of current value
    uint32_t seed               = 400;   // RNG seed (reproducibility)
    size_t reportEvery          = 10;   // print stats every N generations
    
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


