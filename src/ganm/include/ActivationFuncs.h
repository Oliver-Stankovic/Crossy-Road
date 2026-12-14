#pragma once
#include <algorithm>
#include <cmath>

//-----------------------------------------------------------------------------------------
//aktivacijske funkcije
//-----------------------------------------------------------------------------------------
double ReLU(const double x)
{
    return std::max(0.0, x);
}

double Sigmoid(const double x)
{
    return 1.0 / (1.0 + exp(-x));
}