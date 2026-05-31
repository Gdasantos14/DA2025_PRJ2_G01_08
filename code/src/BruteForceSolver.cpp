#include "BruteForceSolver.h"
#include <cmath>
#include <iostream>

BruteForceSolver::BruteForceSolver(bool useBacktracking):
    backtracking(useBacktracking), bestProfit(0) {}

std::string BruteForceSolver::solverName() const {
    if(backtracking) {
        return "Brute Force Solver (Backtracking)";
    }
    return "Brute Force Solver";
}

int BruteForceSolver::solve(const std::vector<Pallet>& pallets, int capacity, std::vector<int>& chosenPallets) {
    bestProfit = 0;
    bestSubset.clear();
    chosenPallets.clear();

    if(backtracking) {
        std::vector<int> currentSubset;
        backtrack(pallets, capacity, 0, 0, 0, currentSubset);
    }

    else {
        int n = pallets.size();
        int totalSubsets = 1 << n;

        for(int mask = 0; mask < totalSubsets; mask++) {
            int weight = 0;
            int profit = 0;
            std::vector<int> subset;

            for(int i = 0; i < n; i++) {
                if(mask & (1 << i)) {
                    weight += pallets[i].weight;
                    profit += pallets[i].profit;
                    subset.push_back(pallets[i].id); 
                }
            }

            if(weight <= capacity && profit > bestProfit) {
                bestProfit = profit;
                bestSubset = subset;
            }
        }
    }

    chosenPallets = bestSubset;

    return bestProfit;
}

void BruteForceSolver::backtrack(const std::vector<Pallet>& pallets, int capacity, int index, int currentWeight, int currentProfit, std::vector<int>& currentSubset) {

    if(index == static_cast<int>(pallets.size())) {
        if(currentProfit > bestProfit) {
            bestProfit = currentProfit;
            bestSubset = currentSubset;
        }
        return;
    }

    backtrack(pallets, capacity, index + 1, currentWeight, currentProfit, currentSubset);

    if(currentWeight + pallets[index].weight <= capacity) {
        currentSubset.push_back(pallets[index].id);
        backtrack(pallets, capacity, index + 1, currentWeight + pallets[index].weight, currentProfit + pallets[index].profit, currentSubset);
        currentSubset.pop_back();
    }
}