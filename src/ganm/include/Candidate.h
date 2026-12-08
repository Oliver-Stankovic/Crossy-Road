#pragma once
#include "NeuralNetwork.h"

struct Candidate
{
    NeuralNetwork neuralNetwork;
    double fitness = 0.0;
};