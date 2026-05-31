#ifndef _GENETIC_SOLVER_H_
#define _GENETIC_SOLVER_H_

#include "SolverBase.h"
#include "Pallet.h"
#include <vector>
#include <string>

/**
 * @brief Solver that uses a Genetic Algorithm to solve the 0/1 Knapsack problem.
 * 
 * This class applies evolutionary principles to evolve a population of candidate pallet subsets.
 * Each individual (chromosome) represents a potential solution to the 0/1 Knapsack problem, evaluated by total profit while constrained by truck capacity.
 * 
 * @section algorithm_overview Algorithm Overview
 * 
 * - Each solution is represented as a binary vector (chromosome), where:
 *      - `1` means the pallet is selected;
 *      - `0` means it is not.
 * 
 * - The algorithm starts by generating a random limited group of subsets, called the population.
 * 
 * - The Genetic Algorithm works by maintaining this population of chromosomes and evolving them using:
 *      - **Fitness Evaluation**:
 *          - Computes total profit if the total weight is within truck capacity;
 *          - Assigns 0 profit if over the capacity.
 *          - Has to go through each element of each subset.
 *      - **Selection**:
 *          - Individuals with higher profit are more likely to be selected for crossover.
 *      - **Crossover**:
 *          - The genes correspond to the binary variables representing the presence or absence of a pallet in the subset;
 *          - Two parent chromosomes combine parts of their genes to form a new subset.
 *      - **Mutation**: 
 *          - With a certain probability, pallets from each subset are taken of or added in randomly.
 *      - **Survivor selection**: 
 *          - The new generation of subsets replaces the old one, often retaining the best solution found so far.
 * 
 * - This process repeats over several generations, with the goal of getting better and better solutions.
 * 
 * @section performance_analysis Performance Analysis
 *
 * - **Explanation**:
 *      - For each generation, we create a new group of possible solutions with the population size determined in the method initialization.
 *      - All these possible solutions are binary vectors, with the size equivalent to the number of pallets in the dataset.
 *      - Each of the elements in the solution represent if, for that index, the corresponding pallet is selected or not.
 * 
 * - **Time Complexity**: `O(G * P * n)`
 *      - Where:
 *          - `G` is the number of generations;
 *          - `P` is the population size;
 *          - `n` is the number of pallets.
 *      - Each generation evaluates all individuals' fitness (which takes O(n) time per individual).
 * 
 * - **Space Complexity**: `O(P * n)`
 *      - Where:
 *          - `n` is the number of pallets;
 *          - `P` is the population size.
 *      - Stores the full population of binary vectors, each of size `n`.

 * 
 * @section limitations_analysis Limitations Analysis
 * 
 * - **No guarantees of optimality**:
 *      - Genetic algorithms are heuristic methods, they go through a huge search space intelligently, instead of exhaustively.
 *      - There's no guarantee they'll find the true optimal solution unless they keep producing generations infinitely, which is impossible.
 *      - They may settle on a "good enough" solution but miss the best one.
 *      - The solution quality of this algorithm highly depends on: 
 *          - Population size; 
 *          - Number of generations;
 *          - Mutation rate;
 *          - Crossover strategy.
 *      - Solution quality is especially bad for small populations or few generations.
 * 
 * - **Premature Convergence**:
 *      - If the population becomes too similar too early, the algorithm can get stuck in a local optimum.
 *      - If, for example, the mutation rate is too low or crossover doesn't produce much diversity, we get a **genetic drift** towards a suboptimal region.
 * 
 * - **Parameter Sensitivity**: 
 *      - Performance depends heavily on parameters like:
 *          - Population size;
 *          - Number of generations; 
 *          - Mutation rate;
 *          - Crossover strategy.
 *      - Poor tuning of these parameters can make the algorithm:
 *          - Too slow, if we have a huge population or too many generations;
 *          - Too random, if we have a very high mutation rate;
 *          - Too narrow, if we have low diversity and get stuck early due to premature convergence.
 * 
 * - **Fitness Landscape Issues**:  
 *      - Genetic algorithms work best when the "fitness landscape" is smooth and predictable:
 *          - If we try small genetic changes, we want to get small fitness changes.
 *      - In problems like 0/1 Knapsack, a single change in the subset of pallets can invalidate a solution (make it overweight), which makes the fitness landscape irregular.
 *      - This harsh penalty can mislead the selection process and cause the genetic algorithm to abandon promissing areas.
 * 
 * - **Computational Overhead**:  
 *      - Compared to greedy approximation algorithms, genetic algorithms can be much more expensive due to:  
 *          - Multiple fitness evaluations per generation;
 *          - Randomized operations;
 *          - Maintaining a large population.
 * 
 * - **Lack of Domain Knowledge**:  
 *      - Genetic algorithms are like black boxes, they don't use any problem-specific insight.
 *      - In some cases, hybrid approaches that combine the genetic algorithm with local search might perform pure genetic algorithms.
 * 
 * ### Conclusion:
 *      - Genetic Algorithms provide a practical, heuristic-based approach to solve knapsack variants at scale.
 *      - Best suited for medium to large problem sizes where exhaustive search is impossible.
 *      - Provides high-quality approximations in reasonable time for most real-world applications.
 *      - Best for when we need a decent solution quickly, not necessarily the optimal one.
 *      - Performs better than greedy algorithms in problems with many local optima.
 */

class GeneticSolver: public SolverBase {

    public:

        /**
         * @brief Solve the 0/1 Knapsack problem using genetic algorithm. 
         * 
         * @param pallets Vector of available pallets
         * @param capacity Maximum weight capacity of the truck
         * @param chosenPallets Output vector with chosen pallets identifiers
         * @return int Total profit from select pallets
         */
        int solve(const std::vector<Pallet>& pallets, int capacity, std::vector<int>& chosenPallets) override;

        /**
         * @brief Returns the name of the solver, in this case "Genetic Solver"
         * 
         * @return std::string Name of the solver
         */
        std::string solverName() const override;

    private:

        /**
         * @brief Initializes the population of possible solutions.
         * Creates a population of binary vectors representing the possible solutions to the 0/1 Knapsack problem. 
         * Each individual is a binary vector representing a subset of pallets, with a value 1 indicating that a pallet is selected and 0 if it isn't.
         * 
         * @param numPallets The total number of pallets to choose from
         * @param populationSize The number of possible solutions to generate
         * @return std::vector<std::vector<int>> The initial population
         */
        std::vector<std::vector<int>> initializePopulation(int numPallets, int populationSize);

        /**
         * @brief Evaluates the fitness, int this case profit, of each individual.
         * Calculates the total profit and weight of each subset of pallets, an individual in the population.
         * This profit is set to 0 if the total weight of selected pallets exceeds the truck's capacity.
         * 
         * @param population The population of individuals, each individual is a vector of binary values representing the presence or absence of a pallet. 
         * @param pallets A vector with the available pallets
         * @param capacity The truck's weight capacity
         * @return A vector of pairs (profit, weight), where each profit corresponds to the fitness of an individual
         */
        std::vector<std::pair<int, int>> evaluateFitness(const std::vector<std::vector<int>>& population, const std::vector<Pallet>& pallets, int capacity);

        /**
         * @brief Performs crossover operation on the population. 
         * In the context of the 0/1 Knapsack problem, this method selects pairs of feasible subsets of pallets (individuals) and combines them to produce new ones.
         * The genes correspond to the binary variables representing the presence or absence of a pallet in the subset.
         * A random crossover point is selected, and the genes before that point are exchanged between the two parents.
         * 
         * @param population The current population of pallet-selection solutions 
         */
        void crossover(std::vector<std::vector<int>>& population);

        /**
         * @brief Performs mutation on the population. 
         * Introduces small random changes to existing pallet-selection solutions (individuals).
         * It flips the inclusion/exclusion state of pallets with a given probability. 
         * This helps avoid premature convergence and introduces diversity in the solution space.
         * 
         * @param population The population of individuals representing different feasible subsets of pallets
         * @param mutationRate The probability of changing each pallet's binary variable, which is its "gene"
         */
        void mutate (std::vector<std::vector<int>>& population, double mutationRate);
};

#endif