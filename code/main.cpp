#include "Pallet.h"
#include "DatasetReader.h"
#include "BruteForceSolver.h"
#include "DynamicProgrammingSolver.h"
#include "GreedySolver.h"
#include "ILPSolver.h"
#include "GeneticSolver.h"
#include "AlgorithmAnalysis.h"

#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <fstream>

void showMenu(std::string datasetSuffix) {
    std::cout << "=============================================\n";
    std::cout << "====== 0/1 Knapsack Problem Algorithms ======\n";
    std::cout << "=============================================\n";
    std::cout << "============ Available Algorithms ===========\n";
    std::cout << "1. Select a Different Dataset (Current: " << datasetSuffix << ")\n";
    std::cout << "2. Run Algorithm on Selected Dataset\n";
    std::cout << "3. Measure Algorithm Runtime and Accuracy\n";
    std::cout << "0. Exit\n";
}

void showAlgorithms() {
    std::cout << "============ Available Algorithms ===========\n";
    std::cout << "1. Brute Force Algorithm\n";
    std::cout << "2. Backtracking Algorithm\n";
    std::cout << "3. 2D Dynamic Programming Table Algorithm\n";
    std::cout << "4. 1D Dynamic Programming Array Algorithm\n";
    std::cout << "5. Hash Map Dynamic Programming Algorithm\n";
    std::cout << "6. Greedy Approximation Algorithm\n";
    std::cout << "7. Integer Linear Programming Algorithm with GLPK\n";
    std::cout << "8. Genetic Algorithm\n";
}

void runSolver(int choice, const std::vector<Pallet>& pallets, int capacity) {
    std::vector<int> chosenPallets;
    int profit = 0;
    bool isSmallDataset = (pallets.size() <= 25);

    switch (choice) {
        case 1: {
            if(isSmallDataset) {
                BruteForceSolver solver(false);
                profit = solver.solve(pallets, capacity, chosenPallets);
                std::cout << solver.solverName() << " | Profit: " << profit << "\n";
            }
            else {
                std::cout << "Dataset size is too big!\n";
            }
            break;
        }

        case 2: {
            if(isSmallDataset) {
                BruteForceSolver solver(true);
                profit = solver.solve(pallets, capacity, chosenPallets);
                std::cout << solver.solverName() << " | Profit: " << profit << "\n";
            }
            else {
                std::cout << "Dataset size is too big!\n";
            }
            break;
        }

        case 3: {
            DynamicProgrammingSolver solver(DynamicProgrammingSolver::Strategy::DP_2D);
            profit = solver.solve(pallets, capacity, chosenPallets);
            std::cout << solver.solverName() << " | Profit: " << profit << "\n";
            break;
        }

        case 4: {
            DynamicProgrammingSolver solver(DynamicProgrammingSolver::Strategy::DP_1D);
            profit = solver.solve(pallets, capacity, chosenPallets);
            std::cout << solver.solverName() << " | Profit: " << profit << "\n";
            std::cout << "(Note: Chosen pallets not tracked in 1D strategy)\n";
            break;
        }

        case 5: {
            DynamicProgrammingSolver solver(DynamicProgrammingSolver::Strategy::DP_HASH);
            profit = solver.solve(pallets, capacity, chosenPallets);
            std::cout << solver.solverName() << " | Profit: " << profit << "\n";
            break;
        }

        case 6: {
            GreedySolver solver;
            profit = solver.solve(pallets, capacity, chosenPallets);
            std::cout << solver.solverName() << " | Profit: " << profit << "\n";
            break;
        }

        case 7: {
            ILPSolver solver;
            profit = solver.solve(pallets, capacity, chosenPallets);
            std::cout << solver.solverName() << " | Profit: " << profit << "\n";
            break; 
        }

        case 8: {
            GeneticSolver solver;
            profit = solver.solve(pallets, capacity, chosenPallets);
            std::cout << solver.solverName() << " | Profit: " << profit << "\n";
            break;
        }

        default:
            std::cout << "Invalid solver choice!\n";
            return;
    }

    if(!chosenPallets.empty()) {
        std::cout << "Chosen Pallets: ";
        for(int id:  chosenPallets) {
            std::cout << id << " ";
        }
        std::cout << "\n";
    }
}

int main() {
    std::string datasetSuffix = "01";
    int choice;

    int capacity = 0;
    std::vector<Pallet> pallets;

    bool datasetLoaded = false;

    DatasetReader reader;

    while (true) {
        showMenu(datasetSuffix);
        std::cout << "Select an option: ";
        std::cin >> choice;

        switch (choice) {
            case 0: {
                std::cout << "Exiting...\n";
                return 0;
            }

            case 1: {
                std::cout << "Enter new dataset suffix (e.g. '01', '02'): ";
                std::cin >> datasetSuffix;
                pallets.clear();
                reader.loadDataset(datasetSuffix, capacity, pallets);
                datasetLoaded = !pallets.empty();
                break;
            }

            case 2: {
                if(!datasetLoaded) {
                    reader.loadDataset(datasetSuffix, capacity, pallets);
                    datasetLoaded = !pallets.empty();
                }

                if(!datasetLoaded) {
                    std::cout << "Failed to load dataset.\n";
                    break;
                }

                showAlgorithms();
                int algorithmChoice;
                std::cout << "Select an algorithm to run: ";
                std::cin >> algorithmChoice;
                std::cout << "\n=============================================\n";

                runSolver(algorithmChoice, pallets, capacity);
                std::cout << "=============================================\n";
                break;
            }

            case 3: {
                std::cout << "Start new experiment and clear old results? (y/n): ";
                char clearConfirm;
                std::cin >> clearConfirm;

                if (clearConfirm == 'y' || clearConfirm == 'Y') {
                    std::ofstream out("analysis/algorithms_results.csv");
                    out << "Algorithm,Dataset,Time(ms),Profit,OptimalProfit,Accuracy(%),Size\n";
                    out.close();
                    std::cout << "Cleared previous results.\n";
                }

                if (!datasetLoaded) {
                    pallets.clear();
                    reader.loadDataset(datasetSuffix, capacity, pallets);
                    datasetLoaded = !pallets.empty();
                }

                if (!datasetLoaded) {
                    std::cout << "Failed to load dataset.\n";
                    break;
                }

                bool isSmallDataset = (pallets.size() <= 25);

                std::cout << "Measuring performance...\n";
                measureRuntimeAccuracy(pallets, capacity, datasetSuffix, !isSmallDataset);

                std::cout << "Would you like to generate a plot using Python? (y/n): ";
                char confirm;
                std::cin >> confirm;

                if (confirm == 'y' || confirm == 'Y') {
                    int result = std::system("python3 analysis/PlotResults.py");
                    if (result != 0) {
                        std::cerr << "Failed to run Python script.\n";
                    } else {
                        std::cout << "Plotting completed successfully.\n";
                    }
                }

                break;
            }

            default:
                std::cout << "Invalid choice. Please select a valid option.\n";

            }
        
        std::cout << "\n";
    }
    
    return 0;
}