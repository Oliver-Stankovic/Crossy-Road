#pragma once
#include <iostream>
#include <random>
#include <algorithm>
#include <thread>

#include "Configs.h"
#include "Candidate.h"
#include <SFML/System/Clock.hpp>
#include <SFML/System/Time.hpp>
#include "../../model/Input.hpp"
#include "../../model/Model.hpp"

class GeneticAlgorithm
{
public: 
    GeneticAlgorithm(const GA_Config& config)
        : config(config), rng(config.seed)
    {
        if (this->config.populationSize < 2)
            throw invalid_argument("populationSize must be >= 2");
        if (this->config.eliteCount >= config.populationSize)
            throw invalid_argument("eliteCount must be < populationSize");
        if (this->config.tournamentSize == 0)
            throw invalid_argument("tournamentSize must be >= 1");
    }

    Candidate run(const uint32_t seed, const int maxKoraka)
    {
        initialisePopulation();

        for (size_t gen = 0; gen <= config.generations; gen++)
        {
            if (gen > 0)
                population = nextGeneration();
            Clock cl;
            evaluateAll(population, maxKoraka, seed);
            cout << "evaluateAll() " << cl.restart().asSeconds() << endl;
            sortByFitness(population);
            cout << "sortByFitness() " << cl.restart().asSeconds() << endl;

            if (gen % config.reportEvery == 0) //Report every reportEvery generations
            {
                cout << "Best candidate fitness for generation " << gen << " :" << population.front().fitness << endl;
                double totalFitness = 0;
                for (const Candidate& cand : population)
                    totalFitness += cand.fitness;
                cout << "Average fitness for generation " << gen << " :" << totalFitness / config.populationSize << endl;
            }
        }

        return population.front();
    }

private:

    // NOVO - stvaranje populacije san zaminila sa funkcijon koja svakoj mrezi daje seed
    void initialisePopulation()
    {
        population.clear();
        for (size_t i = 0; i < config.populationSize; i++)
        {
            NN_Config config;
            config.seed = rng();

            population.push_back(Candidate{config});
        }
    }

    static void evaluateRange(Candidate* first, const uint32_t count, const int maxKoraka, const uint32_t seed)
    {
        for (uint32_t i = 0; i < count; i++)
        {
            CrossyRoadModel model(seed); //zelim da ovako radi
            int korak = 0;
            while (model.isPlayerAlive() && korak < maxKoraka + model.getPlayerScore() * 10)
            {
                vector<float> zrake = model.castRays(32);
                vector<double> ulazi = vector<double>(zrake.begin(), zrake.end());
                Input potez = first[i].neuralNetwork.forward(ulazi);

                model.Update(0.016f, potez);
                korak++;
            }
            // if (korak == maxKoraka) cand.fitness = 0; //pretpostavljam da se samo nije micao cijelo vrijeme
            // else
            first[i].fitness = model.getPlayerScore() - model.getTimePassed() * 0.5f;
        }
    }

    //--------------------------------------------------
    //Evaluira sve jedinke u populaciji na temelju odredene
    //funckije kvalitete
    //--------------------------------------------------
    void evaluateAll(vector<Candidate>& pop, const int maxKoraka, const uint32_t seed) const
    {
        vector<unique_ptr<std::thread>> thr;
        thr.resize(10);
        const uint32_t todo = pop.size() / thr.size();
        for (uint32_t i = 0; i < thr.size(); i++)
            thr.at(i) = make_unique<std::thread>(evaluateRange, &pop.at(i * todo), todo, maxKoraka, seed);
        for (uint32_t i = 0; i < thr.size(); i++)
            thr.at(i)->join();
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
    const Candidate& tournamentSelect()
    {
        uniform_int_distribution<size_t> pick(0, population.size() - 1);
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
    NeuralNetwork crossover(const NeuralNetwork& a, const NeuralNetwork& b)
    {
        //NN_Config nnconfig;
        const vector<double> aParams = a.getParameters();
        const vector<double> bParams = b.getParameters();

        NeuralNetwork child {NN_Config()};
        vector<double> child_params;

        for (size_t i = 0; i < aParams.size(); i++) //svi imaju isti broj parametra
        {
            uniform_int_distribution<size_t> coinflip(0, 1);
            if (coinflip(rng) == 0)
                child_params.push_back(aParams[i]);
            else
                child_params.push_back(bParams[i]);
        }

        child.setParameters(child_params);
        return child;
    }

    //---------------------------------------------
    //Promijeni vrijednost parametra za postotak tezine (za sad),
    //prema gore ako je checkval > (1 - vjerojatnosti mutacije) te 
    //prema dolje ako je checkval < vjerojatnosti mutacije
    //---------------------------------------------
    void mutate(NeuralNetwork& network)
    {
        vector<double> params = network.getParameters();

        uniform_real_distribution mutationCheck(0.0, 1.0);

        for (double& weight : params)
        {
            double checkval = mutationCheck(rng);

            if (checkval > (1 - config.mutationRate))
                weight += weight * config.mutationSigma;
            else if (checkval < config.mutationRate)
                weight -= weight * config.mutationSigma;
        }

        network.setParameters(params);
    }

    // ---- Step 5: build the next generation ---------------------------------
    // Precondition: population_ is sorted best-first (so elites are at front).
    vector<Candidate> nextGeneration()
    {
        Clock cl;
        vector<Candidate> next;
        next.reserve(config.populationSize);

        // Elitism: copy the best individuals unchanged so progress is never lost.
        for (size_t i = 0; i < config.eliteCount; i++)
            next.push_back(population[i]);

        // Fill the rest with offspring.
        uniform_real_distribution coin(0.0, 1.0);
        while (next.size() < config.populationSize)
        {
            next.emplace_back(NN_Config());
            // With probability crossoverRate recombine; otherwise clone parent 1.
            if (coin(rng) < config.crossoverRate)
            {
                const Candidate& p1 = tournamentSelect();
                const Candidate& p2 = tournamentSelect();
                next.back().neuralNetwork = crossover(p1.neuralNetwork, p2.neuralNetwork);
            }
            else
                next.back().neuralNetwork = tournamentSelect().neuralNetwork;
            mutate(next.back().neuralNetwork);
        }
        cout << "nextGeneration() " << cl.getElapsedTime().asSeconds() << endl;
        return next;
    }

    GA_Config config;
    mt19937 rng;  // Mersenne Twister: fast, high quality, seedable
    vector<Candidate> population;
};
