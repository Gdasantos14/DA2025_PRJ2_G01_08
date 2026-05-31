#include "GeneticSolver.h"
#include <algorithm>
#include <random>
#include <numeric>

std::string GeneticSolver::solverName() const {
    return "Genetic Solver";
}

int GeneticSolver::solve(const std::vector<Pallet>& pallets, int capacity, std::vector<int>& chosenPallets) {
    const int populationSize = 100;
    const int generations = 200;
    const double mutationRate = 0.05;
    int numPallets = pallets.size();

    std::vector<std::vector<int>> population = initializePopulation(numPallets, populationSize);

    std::vector<int> bestSubset;
    int bestProfit = 0;

    for(int i = 0; i < generations; i++) {
        crossover(population);
        mutate(population, mutationRate);
        std::vector<std::pair<int, int>> fitnessData = evaluateFitness(population, pallets, capacity);

        for (size_t j = 0; j < population.size(); j++) {
            int profit = fitnessData[j].first;
            int weight = fitnessData[j].second;

            if (weight <= capacity && profit > bestProfit) {
                bestProfit = profit;
                bestSubset = population[j];
            }
        }
    }

    for(int i = 0; i < numPallets; i++) {
        if(bestSubset[i] == 1) {
            chosenPallets.push_back(pallets[i].id);
        }
    }

    return bestProfit;
}

std::vector<std::vector<int>> GeneticSolver::initializePopulation(int numPallets, int populationSize) {
    
    std::vector<std::vector<int>> population;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::bernoulli_distribution dist(0.5);

    for(int i = 0; i < populationSize; i++) {
        std::vector<int> individual(numPallets);
        
        for(int j = 0; j < numPallets; j++) {
            individual[j] = dist(gen);
        }

        population.push_back(individual);
    }

    return population;
}

std::vector<std::pair<int, int>> GeneticSolver::evaluateFitness(const std::vector<std::vector<int>>& population, const std::vector<Pallet>& pallets, int capacity) {

    std::vector<std::pair<int, int>> fitness;

    for(const auto& individual: population) {
        int weight = 0, profit = 0;

        for(size_t i = 0; i < individual.size(); i++) {
            if(individual[i]) {
                weight += pallets[i].weight;
                profit += pallets[i].profit;
            }
        }

        if(weight > capacity) {
            profit = 0;
        }

        fitness.emplace_back(profit, weight);
    }

    return fitness;
}

void GeneticSolver::crossover(std::vector<std::vector<int>>& population) {

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, population.size() - 1);
    std::uniform_int_distribution<> point(0, population[0].size() - 1);

    for(size_t i = 0; i < population.size(); i += 2) {

        if(i + 1 >= population.size()) {
            break;
        }

        int crossoverPoint = point(gen);

        for(int j = 0; j < crossoverPoint; j++) {
            std::swap(population[i][j], population[i + 1][j]);
        }
    }
}

void GeneticSolver::mutate(std::vector<std::vector<int>>& population, double mutationRate) {
    
    std::random_device rd;
    std::mt19937 gen(rd());
    std::bernoulli_distribution mutation(mutationRate);

    for(auto& individual : population) {
        for(auto& gene : individual) {
            if(mutation(gen)) {
                gene = 1 - gene;
            }
        }
    }
}