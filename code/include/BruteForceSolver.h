#ifndef _BRUTE_FORCE_SOLVER_H_
#define _BRUTE_FORCE_SOLVER_H_

#include "SolverBase.h"
#include "Pallet.h"
#include <vector>
#include <string>

/**
 * @brief Solver that uses Brute-Force or Backtracking to solve 0/1 Knapsack problem.
 * 
 * This class provides two methods for solving the 0/1 Knapsack problem:
 *      - Brute-Force: It evaluates all possible subsets of pallets;
 *      - Backtracking: It prunes unpromising paths during subset evaluation.
 * 
 * @section algorithm_overview Algorithm Overview
 * 
 * ### Brute Force Approach
 * 
 * - The Brute-force approach generates all possible subsets of pallets.
 * 
 * - Each solution is represented as a bitmask, where each bit corresponds to a pallet:
 *      - `1` means the pallet is selected;
 *      - `0` means it is not.
 * 
 * - The Brute Force algorithm iterates through all possible combinations of pallets:
 * 
 *      - **Mask Enumeration**:
 *          - For `n` items, there are `2^n` possible masks.
 *          - Each mask encodes a unique combination of included/excluded pallets.
 *          - Generates all 2^n binary vectors of length `n`, representing all possible subsets of items.
 * 
 *      - **Feasibility Check**:
 *          - For each mask, it iterates through the bits and sums the weights of selected pallets.
 *          - If the total weight exceeds the capacity, skip to the next mask.
 * 
 *      - **Fitness Evaluation**:
 *          - For feasible masks (within truck's capacity), calculate the total profit of the selected items.
 * 
 *      - **Solution Tracking**:
 *          - Keep track of the maximum value found and the corresponding subset of pallets.
 * 
 * - This exhaustive search guarantees the optimal solution, but is very computationally expensive.
 * 
 * ### Backtracking Approach
 * 
 * - The backtracking algorithm builds solutions incrementally by exploring decisions:
 *      - For each pallet, the algorithm decides to either:
 *          - **Include** the pallet in the truck;
 *          - **Exclude** the pallet.
 * 
 * - The solution is built as a binary tree:
 *      - Each level represents a decision for a specific pallet.
 *      - The left child includes the pallet, the right child excludes it.
 *  
 * - **Pruning/Bounding**:
 *      - If the total weight at any point exceeds the knapsack capacity, that branch is abandoned early (pruned).
 * 
 * - **Recursive Exploration**:
 *      - The algorithm uses a recursive function that tracks the current weight, index and profit of a subset.
 *      - Tries both the inclusion and exclusion of the current pallet.
 * 
 * - **Best Solution Tracking**:
 *      - Keeps track of the highest profit found during recursion.
 * 
 * - This approach avoids evaluating all 2^n subsets by pruning unfeasible branches early, making it faster than brute force in practice for many inputs.
 * 
 * @section performance_analysis Performance Analysis
 * 
 * ### Brute-Force Approach
 * 
 * - **Overview**:
 *      - The brute-force approach evaluates all subsets of pallets, leading to exponential growth due to the increase in the dataset size.
 *      - In the subset, each item can either be present or not. Therefore, for `n` pallets, there are `2^n` possible subsets to evaluate.
 *      - Each subset requires checking if the total weight capacity is within the truck's capacity and computing its profit, which takes linear time in terms of the number of pallets.
 * 
 * - **Time Complexity**: `O(n * 2^n)`
 *      - Where:
 *          - `n` is the number of pallets;
 *          - `2^n` is the number of possible subsets.
 * 
 * - **Space Complexity**: `O(n)`
 *      - Where:  
 *          - `n` is the number of pallets.
 *      - The space required is mainly to store the current subset and the best subset found so far.
 * 
 * ### Backtracking Approach
 * 
 * - **Overview**:
 *      - Backtracking improves on brute-force by prunning unpromissing branches of the solution tree early.
 *      - In the worst-case scenatrio, backtracking still has exponential complexity, in the case we can't exclude any subsets early on.
 *      - However, in pratice, backtracking often excludes the exploration of many subsets, especially if the items have low profit-to-weight ratios.
 * 
 * - **Time Complexity**: `O(2^n)`
 *      - Where:
 *          - `n` is the number of pallets;
 *          - `2^n` is the number of possible subsets.
 * 
 * - **Space Complexity**: `O(n)`
 *      - Where:  
 *          - `n` is the number of pallets.
 *      - Backtracking uses a recursive call stack and also stores the current subset during exploration.
 * 
 * @section limitations_analysis Limitations Analysis
 * 
 * ### Brute-Force Approach
 * 
 * - **Exponential Time Complexity**:
 *      - Brute force checks all `2^n` possible subsets, making it computationally infeasible for even moderately-sized `n` (n > 25).
 *      - Every new item doubles the number of subsets, leading to an immense search space.
 * 
 * - **Not Scalable**:
 *      - The algorithm becomes unusable for real-world knapsack sizes due to its extreme runtime.
 *      - Cannot handle dynamic item sets or real-time decision-making scenarios.
 * 
 * - **No Early Exit or Pruning**:
 *      - Wastes time exploring clearly invalid or non-optimal configurations.
 * 
 * - **High Redundancy in Computation**:
 *      - Recalculates total weight and value for every subset independently, even if they share many common items.
 *      - No memory to reuse of partial results.
 * 
 * ### Backtracking Approach
 * 
 * - **Still Exponential in the Worst Case**:
 *      - Although it prunes infeasible branches, in the worst case it may still need to explore all of the `2^n` subsets.
 *      - Performs particularly bad when many subsets are close to the weight limit.
 * 
 * - **Highly Sensitive to Item Order**:
 *      - The order in which items are considered can greatly affect pruning effectiveness.
 *      - If we put heavy items first, for example, it can lead to near brute-force performance.
 * 
 * - **No Use of Dynamic Programming or Caching**:
 *      - Doesn't store previously computed results so it keeps the brute-force problem of having to re-evaluate the same subproblem multiple times.
 * 
 * - **Limited Scalability**:
 *      - While better than brute force, backtracking still doesn't scale well to large `n`.
 *      - Best suited for small to medium-sized problems where pruning significantly reduces search space.
 *      
 * ### Conclusion:
 *      - For small datasets, brute-force is feasible and guarantees an optimal solution.
 *      - For slightly larger datasets or cases where pruning really affects search space, backtracking provides a smarter alternative to brute force.
 *      - For very large datasets, neither of these algorithms should be used.
 */
class BruteForceSolver: public SolverBase {

    public:

        /**
         * @brief Constructor that creates a solver which can use either brute-force or backtracking to solve the 0/1 Knapsack problem.
         * @param useBacktracking If true, use backtracking instead of pure brute-force
         */
        explicit BruteForceSolver(bool useBacktracking = false);

        /**
         * @brief Solves the 0/1 Knapsack problem using brute-force or backtracking.
         * If backtracking is enabled, it uses the backtracking approach explores subsets, pruning unpromissing branches.
         * If backtracking is disabled, it uses brute-force to evaluate all subsets.
         * 
         * @param pallets Vector of available pallets
         * @param capacity Maximum truck capacity
         * @return int Total profit achieved by selected pallets
         */
        int solve(const std::vector<Pallet>& pallets, int capacity, std::vector<int>& chosenPallets) override;

        /**
         * @brief Returns the name of the solver, either "Brute Force Solver" or "Brute Force Solver (Backtracking)"
         * 
         * @return std::string Name of the solver
         */
        std::string solverName() const override;

    private:

        bool backtracking; // Flag indicating whether backtracking is enabled
        int bestProfit;    // Stores the best profit found until now
        std::vector<int> bestSubset; // Stores the pallets identifiers corresponding to the subset with the best profit

        /**
         * @brief Performs a depth-first search through all possible pallet subsets and prunes the search tree early:
         *      - If the current subset exceeds truck's capacity;
         *      - If the current profit cannot surpass the current best profit.
         * This function is called recursively and updates the bestProfit and bestSubset variables if it finds a better option.
         * 
         * @param pallets A vector representing the pallets to choose from
         * @param capacity Maximum weight capacity of the truck
         * @param index Keeps track of which pallet is currentlu being considered in recursive search
         * @param currentWeight The total weight of the pallets in the current subset
         * @param currentProfit The total profit of the pallets in the current subset
         * @param currentSubset Vector with the identifiers of the pallets included in the current selection
         */
        void backtrack(const std::vector<Pallet>& pallets, int capacity, int index, int currentWeight, int currentProfit, std::vector<int>& currentSubset);
};

#endif