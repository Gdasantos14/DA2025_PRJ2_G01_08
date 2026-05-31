#include "ILPSolver.h"
#include <iostream>

std::string ILPSolver::solverName() const {
    return "Integer Linear Programming Solver (GLPK)";
}

int ILPSolver::solve(const std::vector<Pallet>& pallets, int capacity, std::vector<int>& chosenPallets) {
    return solveILP(pallets, capacity, chosenPallets);
}

int ILPSolver::solveILP(const std::vector<Pallet>& pallets, int capacity, std::vector<int>& chosenPallets) {

    glp_prob *lp;
    lp = glp_create_prob();                 // This creates a new GLPK problem object
    glp_set_prob_name(lp, "0/1 Knapsack");  // Names the problem, just for identification
    glp_set_obj_dir(lp, GLP_MAX);           // Sets it as a maximization problem

    int n = pallets.size();
    int m = 1;

    glp_add_cols(lp, n);  // Adds n decision variables, one for each pallet
    for(int i = 1; i <= n; i++) {
        glp_set_col_kind(lp, i, GLP_BV);                // Sets those variables as binary variables
        glp_set_col_bnds(lp, i, GLP_DB, 0.0, 1.0);      // Sets a double bound, 0 or 1
        glp_set_obj_coef(lp, i, pallets[i - 1].profit); // Sets profit as coefficient of those variables
    }

    glp_add_rows(lp, m);                             // Adds m constraints, we just have 1 weight constraint
    glp_set_row_bnds(lp, 1, GLP_UP, 0.0, capacity);  // Sets an upper bound for the weight, which is the truck's capacity

    int* ind = new int[n + 1];
    double* coef = new double[n + 1];

    for (int i = 1; i <= n; ++i) {
        ind[i] = i;                      // Column index in the matrix
        coef[i] = pallets[i - 1].weight;  // Coefficient of variables in the weight constraint
    }
    glp_set_mat_row(lp, 1, n, ind, coef); // It is telling GPK that for row 1, the row with the weight constraint, 
                                          // we're providing n coefficients, the column indices and the values of those coefficients

    glp_term_out(GLP_OFF);
    glp_simplex(lp, NULL);      // Solves as LP problem, ignoring integer constraints                    
    glp_intopt(lp, NULL);       // Solve as an integer problem

    for(int i = 1; i <= n; i++) {
        if(glp_mip_col_val(lp, i) == 1.0) {             // Returns the final value of the variables
            chosenPallets.push_back(pallets[i - 1].id); // Collects pallet IDs of the selected items
        }
    }

    int totalProfit = glp_mip_obj_val(lp);      // Retrieves the total profit from the solved ILP model

    delete[] ind;
    delete[] coef;
    glp_delete_prob(lp);

    return totalProfit;
}

