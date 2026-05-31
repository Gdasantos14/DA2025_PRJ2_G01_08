#ifndef _ALGORITHM_ANALYSIS_H_
#define _ALGORITHM_ANALYSIS_H_

#include <vector>
#include <string>
#include "Pallet.h"

/** 
 * @file AlgorithmAnalysis.h
 * @brief Function declarations for algorithms runtime and accuracy analysis.
 */

/** @defgroup AlgorithmAnalysis Utilities for analyzing algorithms
 *  @{
 */

/**
 * @brief Checks if a file exists and is not empty.
 * 
 * This function checks whether a file at the specified path exists and contains any data.
 * This function uses the POSIX `stat` function to check the file's existence  and size. The file is considered "not empty" if its size is greater than zero.
 * 
 * @param filename The path to the file that needs to be checked
 * @return True if the file exists and is not empty, false otherwise
 */
bool fileExistsAndNotEmpty(const std::string& filename);

/**
 * @brief Measures and records the runtime, profit, and accuracy of various algorithms, using a given dataset and truck capacity.
 * 
 * This function executes all available algorithms on the provided dataset and calculates their execution times, profits, and accuracy compared to the optimal solution. 
 * The results are written to a CSV file for analysis.
 * 
 * @param pallets The list of pallets representing items to be placed into the truck.
 * @param capacity The capacity of the truck, which is the maximum weight it can carry.
 * @param datasetNumber The identifier for the dataset being used
 * 
 * @note This function writes the results of all algorithm runs to a CSV file named  "algorithms_results.csv" in the current working directory. 
 * The file will include the algorithm name, dataset identifier, execution time (in milliseconds), profit, the optimal profit (from Brute Force), and the accuracy (as a percentage).
 */
void measureRuntimeAccuracy(const std::vector<Pallet>& pallets, int capacity, const std::string& datasetNumber, bool skipOptimal);

#endif