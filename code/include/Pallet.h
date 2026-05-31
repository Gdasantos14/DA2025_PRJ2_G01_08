#ifndef _PALLET_H_
#define _PALLET_H_

#include <string>
#include <iostream>

/**
 * @brief Struct representing a pallet with weight and profit
 */

struct Pallet {
    int id;        // Unique identifier for the pallet
    int weight;    // Weight of the pallet
    int profit;    // Profit associated with the pallet

    /**
     * @brief Default constructor
     */
    Pallet(): id(0), weight(0), profit(0) {}

    /**
     * @brief Parametrized constructor
     * 
     * @param i Pallet ID
     * @param w Pallet weight
     * @param p Pallet profit
     */
    Pallet(int i, int w, int p): id(i), weight(w), profit(p) {}

    /**
     * @brief Calculates profit-to-weight ratio of a pallet, for use in greedy algorithms
     * 
     * @return double The profit-to-weight ratio of a pallet
     */
    double calculateProfitWeightRatio() const {
        if(weight == 0) {
            return 0;
        }
        
        return static_cast<double>(profit) / weight;
    }

    /**
     * @brief Output stream operator for printing a pallet, used for debugging
     * 
     * @param os Output stream to which the pallet is printed
     * @param p The Pallet object to print
     * @return std::ostream& The output stream with the Pallet information
     */
    friend std::ostream& operator<<(std::ostream& os, const Pallet& p) {
        os << "Pallet => [ID = " << p.id << ", Weight = " << p.weight << ", Profit = " << p.profit << "]";
        return os;
    }
};

#endif