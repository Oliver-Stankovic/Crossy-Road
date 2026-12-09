#pragma once
#include <vector>
#include <random>
#include <functional>

#include "Configs.h"
#include "ActivationFuncs.h"
#include "../../model/Input.hpp"

using namespace std;

// neuron ima jednu tezinu za svaki ulaz i jedan bias
struct Neuron
{
    vector<double> weights;
    double bias = 0.0;
    function<double(double)> activation;

    // izlaz neurona
    double calculate(const vector<double>& inputs) const
    {
        // racunamo sumu
        double sum = bias;
        for (size_t i = 0; i < inputs.size(); i++)
            sum += inputs[i] * weights[i];

        // Aktivacijska funkcija
        if (activation)
            sum = activation(sum);
        return sum;
    }
};

class NeuralNetwork
{
public:
    // neurone slazemo u slojeve (skriveni i izlazni)
    NeuralNetwork(const NN_Config& config, mt19937& rng)
    {
        rng.seed(config.seed);
        uniform_real_distribution initValue(config.lowerInit, config.upperInit);
        for (size_t layer = 1; layer < config.architecture.size(); layer++)
        {
            vector<Neuron> neurons;
            for (size_t n = 0; n < config.architecture[layer]; n++)
            {
                Neuron neuron;
                for (size_t i = 0; i < config.architecture[layer - 1]; i++)
                    neuron.weights.push_back(initValue(rng));
                neuron.bias = initValue(rng); //pocetni bias nije 0.0
                neuron.activation = ReLU;

                neurons.emplace_back(neuron);
            }
            layers.emplace_back(neurons);
        }
    }

    NeuralNetwork() = default;

    // prolaz unaprijed: izlazi jednog sloja postaju ulazi sljedeceg
    Input forward(const vector<double>& inputs) const
    {
        vector<double> values = inputs;
        for (const auto& layer : layers)
        {
            vector<double> outputs;
            for (const Neuron& neuron : layer)
                outputs.push_back(neuron.calculate(values));
            values = outputs;
        }
        return chooseMove(values);
    }

    // ukupan broj parametara
    size_t parameterCount() const
    {
        static uint32_t parameterCount = 0;
        if (parameterCount != 0)
            return parameterCount;

        parameterCount = 0;
        for (const auto& layer : layers)
        {
            for (const Neuron& neuron : layer)
                parameterCount += neuron.weights.size() + 1;
        }
        return parameterCount;
    }

    // lista svih tezina i biasa
    vector<vector<Neuron>>& getLayers()
    {
        return layers;
    }

    const vector<vector<Neuron>>& getLayersConst() const
    {
        return layers;
    }

    void setLayers(const vector<vector<Neuron>>& newLayers)
    {
        layers = newLayers;
    }

    // lista svih tezina i biasa
    vector<double> getParameters() const
    {
        vector<double> parameters;
        for (const auto& layer : layers)
        {
            for (const Neuron& neuron : layer)
            {
                for (double weight : neuron.weights)
                    parameters.push_back(weight);
                parameters.push_back(neuron.bias);
            }
        }
        return parameters;
    }

    // uzima listu brojeva i postavlja ih kao tezine i biase
    void setParameters(const vector<double>& parameters)
    {
        size_t index = 0;
        for (auto& layer : layers)
        {
            for (Neuron& neuron : layer)
            {
                for (double& weight : neuron.weights)
                    weight = parameters[index++];
                neuron.bias = parameters[index++];
            }
        }
    }

    void outputParameters() const
    {
        cout << "----------------------" << endl;
        for (const auto& layer : layers)
        {
            cout << endl;
            for (const Neuron& neuron : layer)
            {
                for (const double& weight : neuron.weights)
                    cout << weight << ", ";
                cout << "Bias: " << neuron.bias << endl;
            }
        }
        cout << "---------------------" << endl;
    }

private:
    vector<vector<Neuron>> layers;

    //-------------------------------------
    //Odabir najvece vrijednosti medu 5 izlazna
    //-------------------------------------
    static Input chooseMove(const vector<double>& izlazi)
    {
        const Input potezi[] = {
            Input::None, Input::Left, Input::Right, Input::Up, Input::Down
        };

        size_t najboljiIndeks = 0;
        for (size_t i = 1; i < izlazi.size(); i++)
            if (izlazi[i] > izlazi[najboljiIndeks])
                najboljiIndeks = i;

        return potezi[najboljiIndeks];
    }
};
