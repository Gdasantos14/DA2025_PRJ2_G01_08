#include "DynamicProgrammingSolver.h"
#include <unordered_map>
#include <algorithm>
#include <iostream>
#include <unordered_set>

DynamicProgrammingSolver::DynamicProgrammingSolver(Strategy strategy):
    strategy(strategy) {}

std::string DynamicProgrammingSolver::solverName() const {
    switch (strategy) {
        case Strategy::DP_2D:
            return "Dynamic Programming Solver (2D)";
        case Strategy::DP_1D:
            return "Dynamic Programming Solver (1D)";
        case Strategy::DP_HASH:
            return "Dynamic Programming Solver (Hash Map)";
        default:
            std::cerr << "Error: Invalid strategy in DynamicProgrammingSolver\n";
            std::exit(EXIT_FAILURE);
    }
}

int DynamicProgrammingSolver::solve(const std::vector<Pallet>& pallets, int capacity, std::vector<int>& chosenPallets){
    switch (strategy) {
        case Strategy::DP_2D:
            return solve2D(pallets, capacity, chosenPallets);
        case Strategy::DP_1D:
            return solve1D(pallets, capacity);
        case Strategy::DP_HASH:
            return solveHash(pallets, capacity, chosenPallets);
        default:
            std::cerr << "Error: Invalid strategy in DynamicProgrammingSolver\n";
            std::exit(EXIT_FAILURE);
    }
}

int DynamicProgrammingSolver::solve2D(const std::vector<Pallet>& pallets, int capacity, std::vector<int>& chosenPallets) {
    int n = pallets.size();
    std::vector<std::vector<int>> dp(n + 1, std::vector<int>(capacity + 1, 0));

    for(int i = 1; i <= n; i++) {
        for(int w = 0; w <= capacity; w++) {

            if(pallets[i - 1].weight > w) {
                dp[i][w] = dp[i - 1][w];
            }

            else {
                dp[i][w] = std::max(dp[i - 1][w], dp[i - 1][w - pallets[i - 1].weight] + pallets[i - 1].profit);
            }

        }
    }

    int w = capacity;

    for (int i = n; i > 0 && w >= 0; --i) {
        if (dp[i][w] != dp[i - 1][w]) {
            chosenPallets.push_back(pallets[i - 1].id);
            w -= pallets[i - 1].weight;
        }
    }

    std::reverse(chosenPallets.begin(), chosenPallets.end());
    return dp[n][capacity];
}

int DynamicProgrammingSolver::solve1D(const std::vector<Pallet>& pallets, int capacity) {
    int n = pallets.size();
    std::vector<int> dp(capacity + 1, 0);

    for(int i = 0; i < n; i++) {
        for(int w = capacity; w >= pallets[i].weight; w--) {

            int currentProfit = dp[w - pallets[i].weight] + pallets[i].profit;

            if(currentProfit > dp[w]) {
                dp[w] = currentProfit;
            }

        }
    }

    return dp[capacity];
}


int DynamicProgrammingSolver::solveHash(const std::vector<Pallet>& pallets, int capacity, std::vector<int>& chosenPallets) {
    int n = pallets.size();
    std::vector<std::unordered_map<int, std::pair<int, std::vector<int>>>> dp (n + 1);
    dp[0][0] = {0, {}};

    for(int i = 1; i <= n; i++) {

        for(const auto& entry: dp[i - 1]) {
            int weight = entry.first;
            const auto& infoRest = entry.second;
            int profit = infoRest.first;
            const std::vector<int>& chosen = infoRest.second;

            if(dp[i].find(weight) == dp[i].end() || dp[i][weight].first < profit) {
                dp[i][weight] = {profit, chosen};
            }

            int newWeight = weight + pallets[i - 1].weight;
            if(newWeight <= capacity) {
                int newProfit = profit + pallets[i - 1].profit;

                if(dp[i].find(newWeight) == dp[i].end() || dp[i][newWeight].first < newProfit) {


                    std::vector<int> newChosen = chosen;
                    newChosen.push_back(pallets[i - 1].id);
                    dp[i][newWeight] = {newProfit, newChosen};
                }
            }
        }
    }

    int bestProfit = 0;

    for(const auto& entry:  dp[n]) {
        int profit = entry.second.first;

        if(profit > bestProfit) {
            bestProfit = profit;
            chosenPallets = entry.second.second;
        }
    }
    
    return bestProfit;
}

