#ifndef _SOLVER_BASE_H_
#define _SOLVER_BASE_H_

#include "Pallet.h"
#include <vector>
#include <string>

/**
 * @brief Abstract base class for all solvers of the 0/1 Knapsack problem
 */
class SolverBase {

    public:

        /**
         * @brief Solves the 0/1 Knapsack problem for the given pallets and total capacity
         * 
         * @param pallets Vector of available pallets
         * @param capacity Maximum weight capacity of the truck
         * @param chosenPallets Output vector with all the chosen pallets identifiers
         * @return int Total profit of selected pallets
         */
        virtual int solve(const std::vector<Pallet>& pallets, int capacity, std::vector<int>& chosenPallets) = 0;

        /**
         * @brief Returns the name of the solver, for display and debugging purposes
         * 
         * @return std::string Name of the solver
         */
        virtual std::string solverName() const = 0;

        /**
         * @brief Virtual destructor for cleanup of derived classes
         */
        virtual ~SolverBase() {}
};

#endif