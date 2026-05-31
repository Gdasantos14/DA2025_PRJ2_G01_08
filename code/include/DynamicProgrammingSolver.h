#ifndef _DYNAMIC_PROGRAMMING_SOLVER_H_
#define _DYNAMIC_PROGRAMMING_SOLVER_H_

#include "SolverBase.h"
#include "Pallet.h"
#include <vector>
#include <string>
#include <unordered_map>

/**
 * @brief Solver that uses dynamic programming to solve the 0/1 Knapsack problem.
 * 
 * This class supports three dynamic programming strategies, with three different data structures:
 *      - DP_2D: 2D table, classic approach;
 *      - DP_1D: 1D array, optimized approach to reduce space;
 *      - DP_HASH: Hash map, memory efficient strategy for very large truck capacities.
 * 
 * @section algorithm_overview Algorithm Overview
 * 
 * ### 2D Dynamic Programming Table Approach
 * 
 * - Builds up a table that stores optimal solutions to subproblems:
 *      - Each subproblem considers a subset of pallets and a specific capacity limit.
 * 
 * - A 2D table `dp[i][w]` is created, where:
 *      - `i` represents the first `i` pallets;
 *      - `w` represents a current capacity from `0` to `W`, where `W` is the truck's maximum weight capacity;
 *      - `dp[i][w]` stores the maximum profit achievable using the first `i` oallets with total weight ≤ `w`.
 * 
 * - **Initialization**:
 *      - All entries are initialized to `0`.
 *      - This represents the base case where no pallets or no capacity are available.
 * 
 * - **Table Filling**:
 *      - Iterate over all pallets `i` from `1` to `n`, and all weights `w` from `0` to `W`:
 *          - If the current pallet's weight is less than or equal to `w`:
 *              - Either include it or exclude it and choose the maximum profit of both.
 *          - Else, just exclude the pallet.
 * 
 * - **Optimal Solution**:
 *      - The final answer is in `dp[n][W]`, which holds the maximum value achievable with all `n` pallets and total truck capacity `W`.
 * 
 * - This approach avoids redundant computation by storing and reusing subproblem results.
 * 
 * - It guarantees the optimal solution and runs efficiently for reasonable values of `n` and `W`.
 * 
 * - Easy to implement and allows straightforward reconstruction of pallets used for each solution.
 * 
 * ### 1D Dynamic Programming Array Approach
 * 
 * - Optimizes the classic 2D DP approach by reducing the memory usage from `O(n * W)` to `O(W)`, where:
 *      - `n` is the number of pallets;
 *      - `W` is the truck's maximum weight capacity.
 * 
 * - A 1D array `dp[w]` is used, where:
 *      - `w` ranges from `0` to `W`;
 *      - `dp[w]` stores the maximum profit achievable with total weight ≤ `w`.
 * 
 * - **Initialization**:
 *      - All entries in `dp` are initialized to `0`.
 *      - This represents the base case: no pallets selected, zero profit.
 * 
 * - **Array Filling**:
 *      - For each pallet `i` from `0` to `n - 1`:
 *          - Traverse the array **in reverse order** to avoid using the same item multiple times:
 *              - For each weight `w`, if the pallet fits, choose the better of:
 *                  - The best value we already had without including the pallet;
 *                  - The profit we would get by including the current pallet.
 *          - This ensures that each pallet is used at most once.
 * 
 * - **Optimal Solution**:
 *      - The final answer is in `dp[W]`, which holds the maximum profit achievable with total truck capacity `W`.
 * 
 * - This approach reuses previous results in-place, drastically saving memory compared to the 2D table.
 * 
 * - It guarantees the optimal solution and is especially suitable when `W` is large but memory is limited.
 * 
 * ### Hash Map Dynamic Programming Approach
 * 
 * - Instead of using a 1D array to store all possible weights, this approach uses a **hash map** to only store the weights that are achievable.
 * 
 * - Instead of using a fixed-size DP array indexed by weights (which can be large and sparse), we use a hash map where the **key** is the current total weight, and the **value** is a pair consisting of:
 *      - The maximum profit achievable with that weight;
 *      - The list of pallet IDs chosen to achieve that profit.
 * 
 * - Initialization:
 *   The DP starts with `dp[0][0] = {0, {}}` meaning with zero items, zero weight leads to zero profit and no pallets chosen.
 * 
 * - **Item Processing**:
 *      - For each pallet, we iterate over the currently achievable weights and profits stored in `dp[i-1]`.
 *      - For each such state `(weight, profit, chosen pallets)`:
 *          - We carry forward the state without adding the current pallet.
 *          - We consider adding the current pallet if the new weight does not exceed capacity, updating the profit and recording the pallet ID if this leads to a better profit.
 * 
 * 
 * - The hash map dynamically grows as new weights and values are computed for each item.
 * 
 * - We only store states that are actually achievable, which is more memory-efficient, especially when capacity is very large but only a small subset of weights is reachable.
 * 
 *  - We avoid iterating over all weights from 0 to capacity at each step, saving time.
 * 
 * - The DP naturally tracks the pallets chosen to achieve the maximum profit for each weight, so no separate backtracking is needed.
 *  
 * - After processing all pallets, we find the maximum profit over all achievable weights, and return both the profit and the list of chosen pallets that achieve it.
 * 
 * - While the theoretical maximum number of weights achievable is `W`, in practice the number of weights reached is often much smaller because:
 *          - Many weights are not reachable from the given combination of pallet weights.
 *          - Duplicate weight states with lower profit are discarded, reducing the growth of the map.
 * - This means that, instead of always looping over all `W` weights, we often work with a much smaller set of active states, making this method efficient for sparse input spaces.
 * 
 * @section performance_analysis Performance Analysis
 * 
 * ### 2D Dynamic Programming Table Approach
 * 
 * - **Overview**: 
 *      - For each `n` items, we iterate through all capacities from 0 to maximum truck's capacity.
 *      - That results in a total of `n * W` subproblems to solve.
 *      - Each cell is computed in constant time.
 * 
 * - **Time Complexity**: `O(n * W)`
 *      - Where:
 *          - `n` is the number of pallets;
 *          - `W` is the truck's weight capacity.
 * 
 * - **Space Complexity**: `O(n * W)`
 *      - Where:
 *          - `n` is the number of pallets;
 *          - `W` is the truck's weight capacity
 *      - Requires storing an n * W table, which can grow too large when either the number of pallets grows large or the truck's capacity is too big.
 * 
 * ### 1D Dynamic Programming Array Approach
 * 
 * - **Overview**:
 *      - Similar to 2D DP, we iterate through `n` items, and, for each item, we update all possible capacities from 'W' down to 0. 
 *      - The reason we iterate backwards is to prevent overwriting values we still need from the previous iteration.
 *      - Each update takes constant time.
 * 
 * - **Time Complexity**: `O(n * W)`
 *      - Where:
 *          - `n` is the number of pallets;
 *          - `W` is the truck's weight capacity.
 * 
 * - **Space Complexity**: `O(w)`
 *      - Where:
 *          - `W` is the truck's weight capacity.
 *      - We only maintain a single array of size `W + 1`, which represents the best profit achievable for each weight, from 0 to truck's maximum weight capacity.
 * 
 * ### Dynamic Programming Hash Map Approach
 * 
 * - **Overview**:
 *      - We only store the weights that we actually reach while trying different combinations of pallets.
 *      - For each pallet, we iterate over the currently stored weights in the map.
 *      - For every existing weight state, we consider two possibilities:
 *          1. Skip the current pallet and carry forward the existing profit and chosen items.
 *          2. Take the current pallet if it fits, updating profit and recording the pallet ID.
 *      - This dynamic state expansion naturally tracks achievable weights and corresponding profits.
 * 
 * - **Time Complexity**: `O(n * k)`
 *      - Where:
 *          - `n` is the number of pallets;
 *          - `k` is the number of distinct weight states reached.
 *      - Hash map operations add slight overhead, but often `k << W` (capacity), resulting in efficient runtime for sparse weight spaces.
 * 
 * - **Space Complexity**: `O(k)`
 *      - Where:  
 *          - `k` is the number of reachable weights.
 *      - Only reachable weight states are stored, significantly saving memory compared to a full DP array of size `O(n * W)`.
 * 
 * @section limitations_analysis Limitations Analysis
 * 
 * ### 2D Dynamic Programming Table Approach
 * 
 * - **High Space Complexity**:
 *      - The algorithm creates a 2D table of size `n * W`, where `n` is the number of pallets and `W` is the truck's weight capacity.
 *      - This consumes `O(n * W)` memory, which becomes prohibitive for large values of `W` or large datasets.
 * 
 * - **Limited Scalability**:
 *      - Works well for small to medium values of `n` and `W`, but becomes impractical for:
 *          - `W` in the tens or hundreds of thousands;
 *          - Very large-scale datasets.
 *      - Memory usage can exceed hardware limits, causing crashes or slowdowns.
 * 
 * - **Uniform Resolution**:
 *      - The table treats all capacities equally, even those never reached by a subset.
 *      - This leads to unnecessary computation and storage for irelevant values in the table.
 * 
 * - **Redundant Computation**:
 *      - Although it avoids full recomputation like brute-force, it still fills the entire table regardless of how sparse or dense the valid state space is.
 * 
 * - **Performance Bottleneck for Large Capacities**:
 *      - Even when the dataset is small, large truck capacities alone can make the algorithm too slow or memory-intensive to run.
 * 
 * ### 1D Dynamic Programming Array Approach
 * 
 * - **Reverse Iteration Required**:
 *      - Requires careful reverse iteration over weights to avoid overwriting values during updates.
 *      - Mistakes in the iteration order can lead to incorrect results.
 *      - Makes the code slightly harder to understand and debug than the 2D version.
 * 
 * - **Harder to Trace Intermediate States**:
 *      - Unlike the 2D table, which preserves the full decision process, the 1D array overwrites values.
 *      - Makes it harder to reconstruct which pallets were selected to form the optimal solution, we lose the ability to trace back.
 *      - There's a high risk of incorrect reconstruction if not carefully implemented with sufficient backtracking.
 *      - The necessity to use more complex backtracking data structure will affect the space efficiency that makes this solution more atractive.
 *      - That's why we decided to not implement backtracking.
 * 
 * - **Full Capacity Range Still Required**:
 *      - Even if many weights are never reachable, the array size must still be `W + 1`.
 *      - Inefficient when the valid capacity range is sparse or narrow.
 * 
 * ### Dynamic Programming Hash Map Approach
 * 
 * - **Increased Overhead from Hashing**:
 *      - Hash maps incur extra overhead on insertions and lookups compared to array indexing used in classical 1D or 2D DP solutions.
 *      - This overhead can impact runtime, especially when the number of reachable weights (keys) grows large.
 * 
 * - **Duplicate State Management**:
 *      - Adding each new pallet can generate weight states already present in the map.
 *      - The algorithm must carefully update states to retain only the best profit per weight, preventing redundant or suboptimal entries.
 *      - Without proper deduplication/pruning, the map can balloon in size and slow down computation.
 * 
 * - **Unbounded Growth in Worst Case**:
 *      - Although the method targets sparse reachable states, certain inputs with small pallet weights can cause the number of keys to approach the capacity `W`.
 *      - In such cases, the hash map approach may lose its memory advantage.
 * 
 * - **Implementation Complexity**:
 *      - Unlike straightforward 1D or 2D DP arrays, hash map-based DP requires:
 *          - Avoiding modifications of the map while iterating over it (often requiring copies or buffering).
 *          - Careful handling of edge cases around overlapping keys and updating states.
 *      - This complexity can increase the risk of bugs and make debugging more difficult.
 * 
 * - **Lack of Implicit Ordering**:
 *      - Hash maps do not maintain elements in any specific order.
 *      - This can complicate reconstructing the optimal solution path, requiring explicit storage
 *        of chosen items and careful backtracking.
 * 
 * ### Conclusion:
 *      - For small datasets, where a clear logic and certainty of correctness are the main goals, the use of a 2D table seems to be the best choice.
 *      - For instances with moderate item count and a larger capacity where we don't care much about knowing which pallets were chosen, a 1D array is a better choice for saving space.
 *      - For very large capacities and sparse weight combinations where memory is a concern, is better to use an hash map.
 */
class DynamicProgrammingSolver: public SolverBase {

    public:

        /**
         * @brief Enum to specify the dynamic programming strategy.
         */
        enum class Strategy {
            DP_2D,
            DP_1D,
            DP_HASH
        };

        /**
         * @brief Constructor for the dynamic programming solver.
         * @param strategy Strategy to use: DP_2D (default), DP_1D or DP_HASH.
         */
        explicit DynamicProgrammingSolver(Strategy strategy = Strategy::DP_2D);

        /**
         * @brief Solves the 0/1 Knapsack problem using the selected dynamic programming strategy.
         * 
         * @param pallets Vector of pallets to choose from
         * @param capacity Maximum weight capacity of the truck
         * @param chosenPallets Output vector of selected pallets identifiers
         * @return int The total profit obtained with the best subset
         */
        int solve (const std::vector<Pallet>& pallets, int capacity, std::vector<int>& chosenPallets) override;

        /**
         * @brief Returns the name of the solver based on the selected dynamic programming strategy:
         *      - "Dynamic Programming Solver (2D)"
         *      - "Dynamic Programming Solver (1D)"
         *      - "Dynamic Programming Solver (Hash Map)"
         * 
         * @return std::string Name of the solver
         */
        std::string solverName() const override;

    private:
        
        Strategy strategy; // Strategy currently being used by the solver

        /**
         * @brief Solves the 0/1 Knapsack problem using a 2D dynamic programming table. 
         * It constructs a DP table where dp[i][w] stores the maximum profit using the first i items with weight limit w.
         * 
         * @param pallets Vector of available pallets
         * @param capacity Maximum truck capacity
         * @param chosenPallets Output vector with chosen pallets identifiers
         * @return int Maximum achievable profit within weight capacity
         */
        int solve2D(const std::vector<Pallet>& pallets, int capacity, std::vector<int>& chosenPallets);

        /**
         * @brief Solves the 0/1 Knapsack problem using a 1D dynamic programming array. 
         * It uses a single 1D array where dp[w] represents the best profit for weight w, updated in reverse order.
         * 
         * @param pallets A vector with all the pallets we can choose from
         * @param capacity Maximum weight truck can carry
         * @return int Total profit of the selected pallets
         */
        int solve1D(const std::vector<Pallet>& pallets, int capacity);

        /**
         * @brief Solves the 0/1 Knapsack problem using a hash map. 
         * This version uses an unordered_map to store only reachable weight-profit pairs, reducing memory usage for large capacity values.
         * 
         * @param pallets Vector with the selectable pallets
         * @param capacity Truck's full weight capacity
         * @param chosenPallets Output vector with the selected pallets identifiers
         * @return int Maximum profit achievable for the available pallets and weight limit
         */
        int solveHash(const std::vector<Pallet>& pallets, int capacity, std::vector<int>& chosenPallets);

};

#endif