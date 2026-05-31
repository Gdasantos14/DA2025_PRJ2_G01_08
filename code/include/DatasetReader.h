#ifndef _DATASET_READER_H_
#define _DATASET_READER_H_

#include <string>
#include <vector>
#include "Pallet.h"

/**
 * @brief Utility class to load dataset information from CSV files
 * It reads:
 *      - Truck capacity and number of pallets from "data/TruckAndPallets_<suffix>.csv"
 *      - Pallet data (id, weight, profit) from "data/Pallets_<suffix>.csv"
 */
class DatasetReader {

    public:

        /**
         * @brief Loads the dataset from CSV files
         * 
         * @param suffix Identifier number of the dataset
         * @param capacity Output parameter to store the truck's capacity
         * @param pallets Output vector to store the loaded pallets
         */
        static void loadDataset(const std::string& suffix, int& capacity, std::vector<Pallet>& pallets);
};

#endif