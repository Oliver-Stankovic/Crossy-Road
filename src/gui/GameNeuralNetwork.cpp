#include "Game.hpp"
#include "../ganm/include/NeuralNetwork.h"
#include "../ganm/include/GeneticAlgorithm.h"
#include "Base64.hpp"

template<typename T>
void AppendData(string& str, const T data)
{
    for (uint32_t i = 0; i < sizeof(T); i++)
        str += reinterpret_cast<const char*>(&data)[i];
}

template<typename T>
T ReadData(string& str, uint32_t& offset)
{
    T data;
    for (uint32_t i = 0; i < sizeof(T); i++)
        reinterpret_cast<char*>(&data)[i] = str.at(i + offset);
    offset += sizeof(T);
    return data;
}

int main()
{
    const int32_t maxSteps = 50;

    bool train;
    cout << "Train? 0/1" << endl;
    cin >> train;
    unique_ptr<Candidate> best;
    if (train)
    {

        GA_Config gaConfig;
        GeneticAlgorithm algoritam(gaConfig);

        best = make_unique<Candidate>(algoritam.run(gaConfig.levelSeeds, maxSteps));

        cout << "Number of candidates: " << gaConfig.populationSize << endl;
        cout << "Best candidate fitness: " << best->fitness << endl;

        cout << "Best candidate weights: ";
        string data;
        const auto& layers = best->neuralNetwork.getLayers();
        AppendData(data, static_cast<uint32_t>(layers.size()));
        for (int32_t i = 0; i < layers.size(); i++)
        {
            AppendData(data, static_cast<uint32_t>(layers.at(i).size()));
            for (int32_t j = 0; j < layers.at(i).size(); j++)
            {
                AppendData(data, static_cast<uint32_t>(layers.at(i).at(j).weights.size()));
                for (int32_t k = 0; k < layers.at(i).at(j).weights.size(); k++)
                    AppendData(data, layers.at(i).at(j).weights.at(k));
                AppendData(data, layers.at(i).at(j).bias);
            }
        }
        string out;
        Base64::Encode(data, out);
        cout << out << endl;
    }
    else
    {
        cout << "Paste base64 weights: ";
        string in, out;
        uint32_t offset = 0;
        cin >> in;
        Base64::Decode(in, out);
        best = make_unique<Candidate>();
        auto& layers = best->neuralNetwork.getLayers();
        layers.resize(ReadData<uint32_t>(out, offset));
        for (int32_t i = 0; i < layers.size(); i++)
        {
            layers.at(i).resize(ReadData<uint32_t>(out, offset));
            for (int32_t j = 0; j < layers.at(i).size(); j++)
            {
                layers.at(i).at(j).weights.resize(ReadData<uint32_t>(out, offset));
                for (int32_t k = 0; k < layers.at(i).at(j).weights.size(); k++)
                    layers.at(i).at(j).weights.at(k) = static_cast<float>(ReadData<double>(out, offset));
                layers.at(i).at(j).bias = static_cast<float>(ReadData<double>(out, offset));
            }
        }
    }
    uint32_t seed;
    cout << "Seed?" << endl;
    cin >> seed;

    int32_t counter = 0;
    CrossyRoadModel model(seed);
    Game game(model);
    game.Start(false);
    while (game.isRunning() && counter < maxSteps + model.getPlayerScore() * 500)
    {
        Input nextMove = Input::None;
        if (model.isPlayerAlive())
        {
            vector<float> zrake = model.castRays(24);
            vector<double> ulazi = vector<double>(zrake.begin(), zrake.end());
            nextMove = best->neuralNetwork.forward(ulazi);
        }
        model.Update(0.05f, nextMove);
        game.Update(seconds(0.05f));

        sleep(milliseconds(100));
        counter++;
    }
}