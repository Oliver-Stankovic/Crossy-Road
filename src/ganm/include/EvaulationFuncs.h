#pragma once
#include "Candidate.h"

//-----------------------------------------------------------------------------------------
//evaluacijske funkcije
//-----------------------------------------------------------------------------------------
template <typename T>
T squDiff(T a, T b)
{
    T diff = a - b;
    return diff * diff;
}

template <typename T>
T diffOfSqu(T a, T b)
{
    return (a * a) - (b * b);
}
//------------------------------------------
//Racuna srednju vrijednost srednjih vrijednost
//kvadrirane razlike izmedu izlaza mreze i trazene
//vrijednosti
//------------------------------------------
void SquaredDiffAvg(Candidate& cand, const vector<vector<double>>& input, const vector<vector<double>>& target)
{
    double totalError = 0.0;
    for (size_t i = 0; i < input.size(); i++)
    {
        vector<double> output = cand.neuralnetwork.forward(input[i]);
        double inputError = 0.0;
        for (size_t j = 0; j < output.size(); j++)
            inputError += squDiff(output[j], target[i][j]);
        totalError += inputError / output.size();
    }
    cand.fitness = totalError / input.size();
}

void BinFunction(Candidate& cand, const vector<vector<double>>& input, const vector<vector<double>>& target)
{
    double totalError = 0.0;
    for (size_t i = 0; i < input.size(); i++)
    {
        vector<double> output = cand.neuralnetwork.forward(input[i]);
        double inputError = 0.0;
        for (size_t j = 0; j < output.size(); j++)
        {
            double decision = (output[j] >= 0.5) ? 1 : 0;
            inputError += squDiff(decision, target[i][j]);
        }
        totalError += inputError / output.size();
    }
    cand.fitness = totalError / input.size();
}