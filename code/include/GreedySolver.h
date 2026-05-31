#ifndef _GREEDY_SOLVER_H_
#define _GREEDY_SOLVER_H_

#include "SolverBase.h"
#include "Pallet.h"
#include <vector>
#include <string>
#include <algorithm>

/**
 * @brief Greedy approximation solver for the 0/1 Knapsack problem.
 *
 * This class implements a heuristic approach to the 0/1 Knapsack problem.
 * It selects pallets based on their profit-to-weight ratio (value density) in descending order, and greedily picks them until:
 *      - The truck’s capacity is full
 *      - No more pallets can be added.
 * 
 * This is an approximation algorithm and does not guarantee an optimal solution.
 * Unlike the fractional knapsack problem, items cannot be split, so the greedy solution may leave some capacity unused or miss better combinations.
 * It is just an attempt to solve an NP-Complete problem in polynomial time.
 * 
 * @section algorithm_overview Algorithm Overview
 * 
 * - It works by selecting items based on a heuristic, in this case, profit-to-weight ratio.
 * 
 * - **Item Sorting**:
 *      - For each pallet, we calculate its profit-to-weight ratio.
 *      - The list of pallets is sorted in descending order of this ratio.
 *      - This prioritizes items that provide the most value for the least weight.
 * 
 * - **Greedy Selection**:
 *      - Starting from the top of the sorted list, we iterate through each item;
 *          - If the item fits in the remaining capacity:
 *              - Include it in the solution;
 *              - Subtract its weight from the remaining capacity.
 *          - Else, skip it entirely.
 * 
 * - **Termination**:
 *      - The process stops when all items have been considered, or no more items fit in the remaining capacity.
 * 
 * - This approach is not suitable when true optimality is required, but is very fast and performs reasonably well in many practical cases:
 *      - When the value-to-weight ratio strongly correlates with the optimal set.
 * 
 * - May yield suboptimal results, especially in edge cases like:
 *      - The pallets with weight bigger than truck's capacity;
 *      - Pallets with zero weight;
 *      - Multiple pallets with same profit-to-weight ratio.
 * 
 * - It is extremely fast and easy to implement, regardless of dataset size.
 * 
 * - The greedy approach tends to perform better for larger datasets than on smaller ones.
 * 
 * - Also tends to perform worse for very big weight capacities.
 * 
 * - Greedy can provide very good approximations for problems with certain properties like:
 *      - Having a large number of items with a wide range of profit-to-weight ratios.
 * 
 * @section performance_analysis Performance Analysis
 * 
 * - **Explanation**:
 *      - The greedy algorithm sorts all pallets by their profit-to-weight ratio in descending order.
 *      - Sorting takes `O(n log n)` time, `n` being the number of pallets available.
 *      - It then iterates through the sorted list and adds pallets to the solution as long as the remaining capacity allows.
 * 
 * - **Time Complexity**: `O(n log n)`
 *      - Where:
 *          - `n` is the number of pallets.
 *      - Sorting the pallets by profit-to-weight ratio: `O(n log n)`.
 *      - Scanning through the list and choosing items: `O(n)`.
 *      - Total: `O(n log n + n) = O(n log n)`. 
 * 
 * - **Space Complexity**: `O(n)`
 *      - Where:
 *          - `n` is the number of pallets.
 *      - A temporary copy of the input vector with the pallets is made to sort.
 *      - No additional large data structures are used.
 * 
 * @section limitations_analysis Limitations Analysis
 * 
 * - **No Guarantee of Optimality**:
 *      - Unlike dynamic programming or exhaustive methods, the greedy algorithm may miss the best combination.
 *      - It only considers individual item efficiency, ignoring how items combine.
 *      - It can easily skip lower-ratio items that, together, would yield a better total profit.
 * 
 * - **Fails in Classic 0/1 Knapsack Scenarios**:
 *      - The greedy method works well for the fractional knapsack where items can be partially included, but:
 *          - In 0/1 knapsack, partial inclusion is not allowed;
 *          - This restriction breaks the optimality of the greedy logic.
 * 
 * - **Heuristic Bias**:
 *      - The algorithm relies solely on the profit-to-weight ratio as a heuristic.
 *      - If two or more items have similar ratios, but different weights or profits, the greedy choice may favor the wrong one.
 * 
 * - **No Flexibility**:
 *      - It cannot adapt to custom constraints or multi-dimensional knapsack variants.
 *      - In real-world logistics or scheduling problems, constraints like stacking, dependencies, or zones often apply, and greedy logic can't accommodate them.
 * 
 * - **Poor Performance in Edge Cases**:
 *      - Some input configurations lead tthe greedy algorithm to dramatically worse solutions than the optimal one.
 *      - For example, a single high-value item with low ratio might be better than many high-ratio low-value items, but greedy will choose the latter.
 * 
 * - **Local decisions**:
 *      - The greedy approach makes local decisions and doesn't keep track of subproblem structure or backtracking.
 *      - In problems with many local optima, this approach can get "trapped" early by making choices that seem best short-term but prevent better combinations later.
 *      - Greedy has no mechanism to backtrack or explore alternative combinations.
 *      - This makes it difficult to analyze or explain *why* a solution was selected or how close it was to optimal.
 * 
 * ### Conclusion:
 *      - The greedy solver is a powerful approximation algorithm that runs in polynomial-time.
 *      - Easy to implement and performs reasonably well on average.
 *      - Best used when:
 *          - Problem instance has a large dataset and only an approximation is needed;
 *          - Value-to-weight ratio aligns well with optimal choices;
 *          - Time efficiency is a critical factor and optimality is not.
 *      - It should not be used when accuracy is critical, especially for small datasets.
 *      - Greedy algorithms make decisions based on immediate, locally optimal choices
 */

class GreedySolver: public SolverBase {

    public:

        /**
         * @brief Solves the 0/1 Knapsack problem using a greedy approach based on profit-to-weight ratio.
         * 
         * @param pallets Vector with available pallets to choose from
         * @param capacity Truck's maximum weight capacity
         * @param chosenPallets Output vector with the identifiers of selected pallets
         * @return int Total profit of all selected pallets in the best subset
         */
        int solve(const std::vector <Pallet>& pallets, int capacity, std::vector<int>& chosenPallets) override;

        /**
         * @brief Returns the name of the solver, "Greedy Solver" in this case.
         * 
         * @return std::string Name of the solver
         */
        std::string solverName() const override;

    private:

        /**
         * @brief Helper function to compare two pallets by their profit-to-weight ratio.
         * 
         * @param a First pallet
         * @param b Second pallet
         * @return true If pallet a has a greater profit-to-weight ratio than pallet b
         * @return false Otherwise
         */
        static bool compareProfitWeightRatio(const Pallet& a, const Pallet& b);
};

#endif