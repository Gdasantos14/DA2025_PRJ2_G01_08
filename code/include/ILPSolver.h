#ifndef _ILP_SOLVER_H_
#define _ILP_SOLVER_H_

#include "SolverBase.h"
#include "Pallet.h"
#include <vector>
#include <string>
#include <glpk.h>

/**
 * @brief Integer Linear Programming Solver for the 0/1 Knapsack problem
 * 
 * This class uses the GLPK library to solve the ILP formulation of the 0/1 Knapsack Problem.
 * GLPK is a powerful open-source library, suitable for solving medium-sized ILP problems. 
 * It performs reasonably well for small to moderately sized problems but might be slower than commercial solvers like CPLEX for very large datasets.
 * It creates an ILP model, sets the objective function, and defines the constraints. 
 * The GLPK solver finds the optimal set of pallets to maximize the profit while respecting the truck's capacity.
 * 
 * @section glpk_installation GLPK installation
 *      - For Linux, on terminal write:
 *          - sudo apt-get install libglpk-dev
 *      - On macOS, use Homebrew:
 *          - brew install glpk
 * 
 * @section ilp_formulation Mathematical Formulation of ILP for 0/1 Knapsack problem
 * 
 * ### Decision Variables:
 * 
 * Let \( x_i \) be a binary decision variable for each pallet \( i \):
 *      - \( x_i = 1 \) if pallet \( i \) is selected.
 *      - \( x_i = 0 \) if pallet \( i \) is not selected.
 * 
 * ### Objective Function: 
 * 
 * The goal is to maximize the total profit, which is the sum of the profit of each selected pallet:
 * 
 * \[
 * \text{Maximize } Z = \sum_{i=1}^{n} p_i \cdot x_i
 * \]
 * 
 * Where:
 *      - \( p_i \) is the profit of pallet \( i \);
 *      - \( x_i \) is the binary decision variable for pallet \( i \);
 *      - \( n \) is the total number of pallets.
 * 
 * ### Contraints: 
 * 
 * **Weight constraint**:
 * The total weight of the selected pallets must not exceed the truck's capacity, \( W \):
 * 
 * \[
 * \sum_{i=1}^{n} w_i \cdot x_i \leq W
 * \]
 * 
 * Where:
 *      - \( w_i \) is the weight of pallet \( i \);
 *      - \( x_i \) is the binary decision variable for pallet \( i \);
 *      - \( W \) is the truck's capacity.
 * 
 * **Binary constraint**: 
 * Each decision variable must be either 0 or 1:
 * 
 * \[
 * x_i \in \{0, 1\}, \quad i = 1, 2, ..., n
 * \]
 * 
 * 
 * @section algorithm_overview Algorithm Overview
 * 
 * ### Integer Linear Programming with GPLK
 * 
 * - This solver formulates the 0/1 Knapsack problem as an Integer Linear Program and solves it using the **GNU Linear Programming Kit (GLPK).
 * 
 * - **Decision Variables**:
 *      - Let `x[i]` be a binary variable for pallet `i`, where:
 *          - `x[i] = 1` → pallet `i` is selected;
 *          - `x[i] = 0` → pallet `i` is not selected.
 * 
 * - **Objective Function**:
 *      - GLPK defines the problem as a maximization problem right from the beginning.
 *      - Since profit is the coefficient of all decision variables, the objective function is correctly set as a profit-maximizing function.
 * 
 * - **Constraints**:
 *      - The only constraint here is the weight constraint that determines solutions as infeasible if the total weight of the subset is larger than truck's capacity.
 * 
 * - **GLPK Solving Strategy**:
 *      - The solver internally uses a two-phase strategy:
 *          - **LP Relaxation**:
 *              - First, the problem is solved as a regular Linear Program (LP) (ignoring integer constraints) using the simplex method.
 *          - **Branch and Bound**:
 *              - Then, it applies branch-and-bound to enforce integer constraints (ensuring all `x[i]` are 0 or 1);
 *              - Subdivides the problem into smaller subproblems by branching on fractional values until it finds an integer solution;
 *              - Uses bounds to prune subproblems that cannot improve the current best solution.
 * 
 * - **Implementation Details**:
 *      - Variables and constraints are created dynamically based on input size (`n` pallets);
 *      - Profit is used as the coefficient in the objective function;
 *      - A single constraint row enforces the total weight limit;
 *      - After solving, we can reconstruct the solution by checking which `x[i]` variables are `1`.
 * 
 * - This method is exact, it always finds the optimal solution as long as computation completes.
 * 
 * - Best suited for small to moderate problem sizes, or when exactness is required and external solver dependencies are acceptable.
 * 
 * @section performance_analysis Performance Analysis
 * 
 * ### Integer Linear Programming with GPLK
 * 
 * - **Explanation**:
 *      - When solving the problem without integer constraints, the algorithm evaluates all possible subsets of `n` pallets resulting in an exponential worst case.
 *      - Usually it is not as inefficient as it looks, being pseudopolynomial for most inputs, thanks to the pruning.
 *      - Despite the theoretical worst-case, GLPK often performs efficiently on small to medium-sized problems. 
 *      - It may struggle with larger or more complex problems.
 *      - The internal optimizations and heuristics of GLPK often allow it to solve problems much faster than naive approaches.
 * 
 * - **Time Complexity**: Theoretically `O(2^n * poly(n, m))`
 *      - Where: 
 *          - `n` is the number of pallets;
 *          - `m` is the number of constraints.
 * 
 * - **Space Complexity**: `O(n)`
 *      - Where: 
 *          - `n` is the number of pallets
 *      - The solver internally allocates space for decision variables, constraints and bounds, so space is primarily linear with respect to the number of pallets. 
 *
 * @section limitations_analysis Limitations Analysis
 * 
 * ### Integer Linear Programming with GPLK
 * 
 * - **Solver Dependency**:
 *      - Relies on an external library, which must be installed, linked and studied properly.
 *      - Portability can be affected if the user doesn't have GLPK installed or restricts external dependencies.
 * 
 * - **Scalability**: 
 *      - While GLPK handles small to medium problem instances quite well, it may struggle with thousands of variables, especially if we also have a lot of constraints. 
 *      - Solver performance can degrade significantly for more complex models with a ton of interdependent constraints.
 * 
 * - **Integer Constraint Overhead**:
 *      - Solving ILPs is significantly harder than solving LPs due to the integer restrictions.
 *      - GLPK tries to use an optimize the problem with branch-and-bound, but still takes much longer than the linear problem, depending on the instance.
 *
 * ### Conclusion:
 *      - The ILP approach provides exact solutions efficiently for moderate sized datasets.
 *      - It is more scalable and maintainable than brute-force or backtracking for real world use.
 *      - However, reliance on external solvers is a practical limitation, together with the exponential growth that makes large or complex problem very impractical.
 */
class ILPSolver: public SolverBase {

    public:

        /**
         * @brief Solves the 0/1 Knapsack problem using Integer Linear Programming with GLPK solver.
         * 
         * @param pallets Vector with pallet possibilities
         * @param capacity Truck's weight capacity
         * @param chosenPallets Output vector with chosen pallets identifiers
         * @return int The total profit of the selected pallets
         */
        int solve(const std::vector<Pallet>& pallets, int capacity, std::vector<int>& chosenPallets) override;

        /**
         * @brief Returns the name of the solver, in this case "Integer Linear Programming Solver (GLPK)"
         * 
         * @return std::string The name of the solver
         */
        std::string solverName() const override;

    private:

        /**
         * @brief Helper function to create and solve the ILP model using GLPK
         * 
         * @param pallets Vector of available pallets
         * @param capacity Truck's maximum weight capacity
         * @param chosenPallets Output vector with chosen pallets identifiers
         * @return int Sum of the profit of all selected pallets
         */
        int solveILP(const std::vector<Pallet>& pallets, int capacity, std::vector<int>& chosenPallets);
};

#endif