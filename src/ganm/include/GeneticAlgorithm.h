#pragma once
#include <iostream>
#include <random>
#include <algorithm>
#include <csignal>
#include <thread>

#include "Configs.h"
#include "Candidate.h"
#include <SFML/System/Clock.hpp>
#include <SFML/System/Time.hpp>
#include "../../model/Input.hpp"
#include "../../model/Model.hpp"
//#include "SFML/Window/Keyboard.hpp"

volatile std::sig_atomic_t finish = 0;

class GeneticAlgorithm
{
public: 
    GeneticAlgorithm(const GA_Config& config)
        : config(config), rng(config.seed), rngNN(config.seed)
    {
        if (this->config.populationSize < 2)
            throw invalid_argument("populationSize must be >= 2");
        if (this->config.eliteCount >= config.populationSize)
            throw invalid_argument("eliteCount must be < populationSize");
        if (this->config.tournamentSize == 0)
            throw invalid_argument("tournamentSize must be >= 1");
    }

    Candidate run(/*const vector<uint32_t>& seeds,*/ const int maxKoraka)
    {
        initialisePopulation();
        vector<uint32_t> seeds = generateSeeds(config.seedsNumber);
        for (size_t gen = 0; gen <= config.generations; gen++)
        {
            if (finish)
                break;
            if (gen > 0)
                population = nextGeneration();
            
            if (gen % config.changeSeeds == 0)
                seeds = generateSeeds(config.seedsNumber); //generiramo nove seed-ove svakih "changeseeds" generacija
            
            evaluateAll(population, maxKoraka, seeds);
            sortByFitness(population);

            if (gen % config.reportEvery == 0) //Report every reportEvery generations
            {
                cout << "[" << config.seed << "] Best candidate fitness for generation " << gen << " :" << population.front().fitness << endl;
                double totalFitness = 0;
                for (const Candidate& cand : population)
                    totalFitness += cand.fitness;
                cout << "[" << config.seed << "] Average fitness for generation " << gen << " :" << totalFitness / config.populationSize << endl;
            }
        }

        return population.front();
    }

private:

    vector<uint32_t> generateSeeds(size_t count)
    {
        vector<uint32_t> seeds;
        seeds.reserve(count);
        for (size_t i = 0; i < count; i++)
            seeds.push_back(rng());
        return seeds;
    }

    // NOVO - stvaranje populacije sam zamijenila sa funkcijom koja svakoj mrezi daje seed
    void initialisePopulation()
    {
        population.clear();
        for (size_t i = 0; i < config.populationSize; i++)
        {
            NN_Config config;
            config.seed = rng();

            population.push_back(Candidate{NeuralNetwork(config, rngNN)});
        }
    }

    //--------------------------------------------------
    //Sve jedinke u dretvi odigraju igru za svaki seed u seeds.
    //Za svaku jedinku se racuna fitness kao medijan score-a na svim seed-ovima
    //--------------------------------------------------
    static void evaluateRange(Candidate* first, const uint32_t count, const int maxKoraka, const vector<uint32_t>& seeds)
    {
        for (uint32_t i = 0; i < count; i++)
        {
            vector<float> scores;
            float avg = 0;
            for (const uint32_t seed : seeds)
            {
                CrossyRoadModel model(seed);
                int32_t step = 0;
                vector<double> lastRays;
                while (model.isPlayerAlive() && step < maxKoraka + model.getPlayerScore() * 50)
                {
                    vector<float> zrake = model.castRays(24);
                    vector<double> ulazi = vector<double>(zrake.begin(), zrake.end());
                    if (lastRays.empty())
                        lastRays = vector<double>(zrake.begin(), zrake.end());
                    ulazi.insert(ulazi.end(), lastRays.begin(), lastRays.end());
                    lastRays = vector<double>(zrake.begin(), zrake.end());
                    Input potez = first[i].neuralNetwork.forward(ulazi);

                    model.Update(0.05f, potez);
                    step++;
                }
                scores.push_back(model.getPlayerScore() - model.getTimePassed() * 0.05f);
                avg += scores.back();
            }
            sort(scores.begin(), scores.end());
            first[i].fitness = scores.at(scores.size() / 2) + avg / scores.size() * 1.f;
        }
    }

    //--------------------------------------------------
    //Evaluira sve jedinke u populaciji na temelju odredene
    //funckije kvalitete
    //--------------------------------------------------
    static void evaluateAll(vector<Candidate>& pop, const int maxKoraka, const vector<uint32_t>& seeds)
    {
        evaluateRange(&pop.at(0), pop.size(), maxKoraka, seeds);
        /*vector<unique_ptr<std::thread>> thr;
        thr.resize(20);
        const uint32_t todo = pop.size() / thr.size();
        for (uint32_t i = 0; i < thr.size(); i++)
            thr.at(i) = make_unique<std::thread>(evaluateRange, &pop.at(i * todo), todo, maxKoraka, seeds);
        for (uint32_t i = 0; i < thr.size(); i++)
            thr.at(i)->join();*/
    }

    static void sortByFitness(vector<Candidate>& pop)
    {
        sort(pop.begin(), pop.end(),
                  [](const Candidate& a, const Candidate& b) {
                      return a.fitness > b.fitness;  // best (highest) first
                  });
    }

    //------------------------------------------------
    //Bira najboljeg od "tournamentSize" nasumicno izabranih kandidata
    //------------------------------------------------
    const Candidate& tournamentSelect(uniform_int_distribution<size_t>& pick)
    {
        const Candidate* winner = &population[pick(rng)];
        for (size_t i = 1; i < config.tournamentSize; i++)
        {
            const Candidate* challenger = &population[pick(rng)];
            if (challenger->fitness > winner->fitness)
                winner = challenger;
        }
        return *winner;
    }

    //----------------------------------------------
    //Za svaki parametar u dijetetu baci novcic i na temelju toga odluci od kojeg
    //ce roditelja prekopirati parametar
    //----------------------------------------------
    NeuralNetwork crossOver(const NeuralNetwork& a, const NeuralNetwork& b, uniform_int_distribution<size_t>& coin)
    {
        NeuralNetwork child{NN_Config(), rngNN};

        child.getLayers().resize(a.getLayersConst().size()); //postavi broj slojeva
        for (uint32_t i = 0; i < a.getLayersConst().size(); i++)
        {
            child.getLayers().at(i).resize(a.getLayersConst().at(i).size()); //postavi broj neurona u sloju
            for (uint32_t j = 0; j < a.getLayersConst().at(i).size(); j++)
            {
                const Neuron& neuronA = a.getLayersConst().at(i).at(j);
                const Neuron& neuronB = b.getLayersConst().at(i).at(j);

                child.getLayers().at(i).at(j).weights.resize(neuronA.weights.size()); //postavi broj tezina u neuronu
                for (uint32_t k = 0; k < neuronA.weights.size(); k++)
                {
                    if (coin(rng) == 0)
                        child.getLayers().at(i).at(j).weights.at(k) = neuronA.weights.at(k);
                    else
                        child.getLayers().at(i).at(j).weights.at(k) = neuronB.weights.at(k);
                }
                if (coin(rng) == 0)
                    child.getLayers().at(i).at(j).bias = neuronA.bias;
                else
                    child.getLayers().at(i).at(j).bias = neuronB.bias;
            }
        }
        return child;
    }

    //---------------------------------------------
    //Mutira parametar za normalnu distribuciju sa srednjom vrijednosti 0 i standardnom devijacijom sigma
    //---------------------------------------------
    void mutateOne(double& weight, bernoulli_distribution& shouldMutate, normal_distribution<double>& noise)
    {
        if (shouldMutate(rng))
            weight += noise(rng);
    }

    //---------------------------------------------
    //Mutira sve parametre mreze
    //---------------------------------------------
    void mutate(NeuralNetwork& network, uniform_real_distribution<double>& mut)
    {
        bernoulli_distribution shouldMutate(config.mutationRate);
        normal_distribution<double> noise(0.0, config.mutationSigma);

        for (auto& layer : network.getLayers())
        {
            for (Neuron& neuron : layer)
            {
                for (double& weight : neuron.weights)
                    mutateOne(weight, shouldMutate, noise);
                mutateOne(neuron.bias, shouldMutate, noise);
            }
        }
    }

    //-------------------------------------
    //Gradi novu generaciju: elitizam + crossover + mutacija
    //-------------------------------------
    vector<Candidate> nextGeneration()
    {
        vector<Candidate> next;
        next.reserve(config.populationSize);

      
        for (size_t i = 0; i < config.eliteCount; i++)
            next.push_back(population[i]);

        NN_Config nnConfig;
      
        uniform_real_distribution coin(0.0, 1.0);
        uniform_real_distribution mutationCheck(0.0, 1.0);
        uniform_int_distribution<size_t> pick(0, population.size() - 1);
        uniform_int_distribution<size_t> coinFlip(0, 1);
        while (next.size() < config.populationSize)
        {
            next.emplace_back(Candidate{NeuralNetwork(nnConfig, rngNN)});
       
            if (coin(rng) < config.crossoverRate)
            {
                const Candidate& p1 = tournamentSelect(pick);
                const Candidate& p2 = tournamentSelect(pick);
                next.back().neuralNetwork = crossOver(p1.neuralNetwork, p2.neuralNetwork, coinFlip);
            }
            else
                next.back().neuralNetwork = tournamentSelect(pick).neuralNetwork;
            mutate(next.back().neuralNetwork, mutationCheck);
        }
        return next;
    }

    GA_Config config;
    mt19937 rng; 
    mt19937 rngNN;
    vector<Candidate> population;
};
