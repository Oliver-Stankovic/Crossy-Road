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
const int32_t totalThreads = 16;
array<unique_ptr<Candidate>, totalThreads> results;
// const array gaConfig = {
//     GA_Config{5000, 200, 40, 60, 0.90, 0.2, 0.2, 0, 1, {1, 2, 3, 4, 5, 6, 7}},  // 50.4
//     GA_Config{5000, 200, 40, 60, 0.85, 0.2, 0.2, 1, 1, {1, 2, 3, 4, 5, 6, 7}},  // 68.7
//     GA_Config{5000, 200, 40, 60, 0.90, 0.3, 0.2, 2, 1, {1, 2, 3, 4, 5, 6, 7}},  // 30.6
//     GA_Config{5000, 200, 40, 60, 0.85, 0.3, 0.2, 3, 1, {1, 2, 3, 4, 5, 6, 7}},  // 83.3
//     GA_Config{5000, 200, 40, 60, 0.90, 0.2, 0.3, 4, 1, {1, 2, 3, 4, 5, 6, 7}},  // 82.3
//     GA_Config{5000, 200, 40, 60, 0.85, 0.2, 0.3, 5, 1, {1, 2, 3, 4, 5, 6, 7}},  // 42.5
//     GA_Config{5000, 200, 40, 60, 0.90, 0.3, 0.3, 6, 1, {1, 2, 3, 4, 5, 6, 7}},  // 25.6
//     GA_Config{5000, 200, 40, 60, 0.85, 0.3, 0.3, 7, 1, {1, 2, 3, 4, 5, 6, 7}},  // 88.0
//
//     GA_Config{5000, 200, 40, 60, 0.90, 0.2, 0.2, 8, 1, {1, 2, 3, 4, 5, 6, 7}},  // 42.4
//     GA_Config{5000, 200, 40, 60, 0.85, 0.2, 0.2, 9, 1, {1, 2, 3, 4, 5, 6, 7}},  // 37.8
//     GA_Config{5000, 200, 40, 60, 0.90, 0.3, 0.2, 10, 1, {1, 2, 3, 4, 5, 6, 7}}, // 62.3
//     GA_Config{5000, 200, 40, 60, 0.85, 0.3, 0.2, 11, 1, {1, 2, 3, 4, 5, 6, 7}}, // 104.2
//     GA_Config{5000, 200, 40, 60, 0.90, 0.2, 0.3, 12, 1, {1, 2, 3, 4, 5, 6, 7}}, // 33.7
//     GA_Config{5000, 200, 40, 60, 0.85, 0.2, 0.3, 13, 1, {1, 2, 3, 4, 5, 6, 7}}, // 59.9
//     GA_Config{5000, 200, 40, 60, 0.90, 0.3, 0.3, 14, 1, {1, 2, 3, 4, 5, 6, 7}}, // 77.6
//     GA_Config{5000, 200, 40, 60, 0.85, 0.3, 0.3, 15, 1, {1, 2, 3, 4, 5, 6, 7}}, // 39.2
// };

/*
const array gaConfig = {
    GA_Config{5000, 200, 40, 60, 0.85, 0.30, 0.20, 0, 1, {1, 2, 3, 4, 5, 6, 7}}, // 50.1
    GA_Config{5000, 200, 40, 60, 0.80, 0.30, 0.20, 1, 1, {1, 2, 3, 4, 5, 6, 7}}, // 27.2
    GA_Config{5000, 200, 40, 60, 0.85, 0.35, 0.20, 2, 1, {1, 2, 3, 4, 5, 6, 7}}, // 29.1
    GA_Config{5000, 200, 40, 60, 0.80, 0.35, 0.20, 3, 1, {1, 2, 3, 4, 5, 6, 7}}, // 104.6
    GA_Config{5000, 200, 40, 60, 0.85, 0.30, 0.25, 4, 1, {1, 2, 3, 4, 5, 6, 7}}, // 25.9
    GA_Config{5000, 200, 40, 60, 0.80, 0.30, 0.25, 5, 1, {1, 2, 3, 4, 5, 6, 7}}, // 89.1
    GA_Config{5000, 200, 40, 60, 0.85, 0.35, 0.25, 6, 1, {1, 2, 3, 4, 5, 6, 7}}, // 27.5
    GA_Config{5000, 200, 40, 60, 0.80, 0.35, 0.25, 7, 1, {1, 2, 3, 4, 5, 6, 7}}, // 33.5

    GA_Config{5000, 200, 40, 60, 0.85, 0.30, 0.20, 8, 1, {1, 2, 3, 4, 5, 6, 7}}, // 24.2
    GA_Config{5000, 200, 40, 60, 0.80, 0.30, 0.20, 9, 1, {1, 2, 3, 4, 5, 6, 7}}, // 70.9
    GA_Config{5000, 200, 40, 60, 0.85, 0.35, 0.20, 10, 1, {1, 2, 3, 4, 5, 6, 7}}, // 18.6
    GA_Config{5000, 200, 40, 60, 0.80, 0.35, 0.20, 11, 1, {1, 2, 3, 4, 5, 6, 7}}, // 81.3
    GA_Config{5000, 200, 40, 60, 0.85, 0.30, 0.25, 12, 1, {1, 2, 3, 4, 5, 6, 7}}, // 89.3
    GA_Config{5000, 200, 40, 60, 0.80, 0.30, 0.25, 13, 1, {1, 2, 3, 4, 5, 6, 7}}, // 93.7
    GA_Config{5000, 200, 40, 60, 0.85, 0.35, 0.25, 14, 1, {1, 2, 3, 4, 5, 6, 7}}, // 126.2
    GA_Config{5000, 200, 40, 60, 0.80, 0.35, 0.25, 15, 1, {1, 2, 3, 4, 5, 6, 7}}, // 40.4
};*/

const array gaConfig = {
    GA_Config{1000, 600, 8, 12, 0.85, 0.30, 0.20, 0, 1, 5, 50}, // 46.6045
    GA_Config{1000, 600, 8, 12, 0.80, 0.30, 0.20, 1, 1, 5, 50}, // 64.4625
    GA_Config{1000, 600, 8, 12, 0.85, 0.35, 0.20, 2, 1, 5, 50}, // 108.054
    GA_Config{1000, 600, 8, 12, 0.80, 0.35, 0.20, 3, 1, 5, 50}, // 93.7425
    GA_Config{1000, 600, 8, 12, 0.85, 0.30, 0.25, 4, 1, 5, 50}, // 18.354
    GA_Config{1000, 600, 8, 12, 0.80, 0.30, 0.25, 5, 1, 5, 50}, // 59.934
    GA_Config{1000, 600, 8, 12, 0.85, 0.35, 0.25, 6, 1, 5, 50}, // 35.766
    GA_Config{1000, 600, 8, 12, 0.80, 0.35, 0.25, 7, 1, 5, 50}, // 43.4625

    GA_Config{1000, 600, 8, 12, 0.85, 0.30, 0.20, 8, 1, 5, 50}, // 27.144
    GA_Config{1000, 600, 8, 12, 0.80, 0.30, 0.20, 9, 1, 5, 50}, // 61.2885
    GA_Config{1000, 600, 8, 12, 0.85, 0.35, 0.20, 10, 1, 5, 50}, // 8.2725
    GA_Config{1000, 600, 8, 12, 0.80, 0.35, 0.20, 11, 1, 5, 50}, // 97.128
    GA_Config{1000, 600, 8, 12, 0.85, 0.30, 0.25, 12, 1, 5, 50}, // 16.557
    GA_Config{1000, 600, 8, 12, 0.80, 0.30, 0.25, 13, 1, 5, 50}, // 75.199
    GA_Config{1000, 600, 8, 12, 0.85, 0.35, 0.25, 14, 1, 5, 50}, // 13.067
    GA_Config{1000, 600, 8, 12, 0.80, 0.35, 0.25, 15, 1, 5, 50}, // 48.0935
};

void Train(const int32_t ID, const int32_t maxSteps)
{
    GeneticAlgorithm algoritam(gaConfig.at(ID));
    results.at(ID) = make_unique<Candidate>(algoritam.run(maxSteps));
}

static void sigint(int)
{
    finish = true;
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
        std::signal(SIGINT, sigint);

        //Create a separate thread for each GA config mentioned above to test in parallel
        vector<unique_ptr<std::thread>> thr;
        thr.resize(totalThreads);
        for (uint32_t i = 0; i < thr.size(); i++)
            thr.at(i) = make_unique<std::thread>(Train, i, maxSteps);
        for (uint32_t i = 0; i < thr.size(); i++)
            thr.at(i)->join();
        for (uint32_t i = 0; i < thr.size(); i++)
            cout << "Seed " << gaConfig.at(i).seed << " fitness: " << results.at(i)->fitness << endl;

        //Determine best fitness out of all setting tests
        uint32_t bestID = 0;
        for (uint32_t i = 1; i < thr.size(); i++)
            if (results.at(i)->fitness > results.at(bestID)->fitness)
                bestID = i;
        best = std::move(results.at(bestID));

        cout << "Best candidate fitness: " << best->fitness << endl;

        cout << "Best candidate weights: ";

        //Save weights as a base64 string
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

        //Create a new candidate using an exported base64 string as input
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
                layers.at(i).at(j).activation = ReLU;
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
    vector<double> lastRays;
    while (game.isRunning() && counter < maxSteps + model.getPlayerScore() * 50)
    {
        Input nextMove = Input::None;
        if (model.isPlayerAlive())
        {
            vector<float> zrake = model.castRays(24);
            vector<double> ulazi = vector<double>(zrake.begin(), zrake.end());
            if (lastRays.empty())
                lastRays = vector<double>(zrake.begin(), zrake.end());
            ulazi.insert(ulazi.end(), lastRays.begin(), lastRays.end());
            lastRays = vector<double>(zrake.begin(), zrake.end());
            nextMove = best->neuralNetwork.forward(ulazi);
        }
        model.Update(0.05f, nextMove);
        game.Update(seconds(0.05f));
        counter++;
    }
}
