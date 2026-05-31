#include "GreedySolver.h"
#include <algorithm>

std::string GreedySolver::solverName() const {
    return "Greedy Solver";
}

bool GreedySolver::compareProfitWeightRatio(const Pallet& a, const Pallet& b) {
    return a.calculateProfitWeightRatio() > b.calculateProfitWeightRatio();
}

int GreedySolver::solve(const std::vector<Pallet>& pallets, int capacity, std::vector<int>& chosenPallets) {
    std::vector<Pallet> sortedPallets = pallets;
    std::sort(sortedPallets.begin(), sortedPallets.end(), compareProfitWeightRatio); 

    int currentWeight = 0;
    int currentProfit = 0;
    chosenPallets.clear();

    for(const auto& pallet: sortedPallets) {

        if(currentWeight + pallet.weight <= capacity) {
            currentWeight += pallet.weight;
            currentProfit += pallet.profit;
            chosenPallets.push_back(pallet.id);
        }
    }

    return currentProfit;
}