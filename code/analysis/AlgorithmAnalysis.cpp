#include <chrono>
#include <fstream>
#include <iomanip>
#include <sys/stat.h>
#include "BruteForceSolver.h"
#include "DynamicProgrammingSolver.h"
#include "GreedySolver.h"
#include "ILPSolver.h"
#include "GeneticSolver.h"
#include "AlgorithmAnalysis.h"

bool fileExistsAndNotEmpty(const std::string& filename) {
    struct stat buffer;

    return (stat(filename.c_str(), &buffer) == 0 && buffer.st_size > 0);
}

void measureRuntimeAccuracy(const std::vector<Pallet>& pallets, int capacity, const std::string& datasetNumber, bool skipOptimal) {
    std::string filename = "analysis/algorithms_results.csv";
    bool hasHeader = fileExistsAndNotEmpty(filename);
    
    std::ofstream out(filename, std::ios::app);
    out << std::fixed << std::setprecision(2);

    if (!hasHeader) {
        out << "Algorithm,Dataset,Time(ms),Profit,OptimalProfit,Accuracy(%)\n";
    }

    int BFProfit = -1;

    // -------- Brute Force (only for small datasets) --------
    if (!skipOptimal) {
        std::vector<int> chosenBF;
        BruteForceSolver BFSolver(false);

        auto start = std::chrono::high_resolution_clock::now();
        BFProfit = BFSolver.solve(pallets, capacity, chosenBF);
        auto end = std::chrono::high_resolution_clock::now();
        double BFTime = std::chrono::duration<double, std::milli>(end - start).count();

        out << "BruteForce," << datasetNumber << "," << BFTime << "," << BFProfit << "," << BFProfit << ",100.00," << "\n";

        // -------- Backtracking --------
        std::vector<int> chosenBT;
        BruteForceSolver BTSolver(true);

        start = std::chrono::high_resolution_clock::now();
        int BTProfit = BTSolver.solve(pallets, capacity, chosenBT);
        end = std::chrono::high_resolution_clock::now();
        double BTTime = std::chrono::duration<double, std::milli>(end - start).count();
        double BTAccuracy = BFProfit > 0 ? 100.0 * BTProfit / BFProfit : -1;

        out << "Backtracking," << datasetNumber << "," << BTTime << "," << BTProfit << "," << BFProfit << "," << BTAccuracy << "\n";
    } else {
        // -------- Use DP_2D as reference for large datasets --------
        std::vector<int> dummyChosen;
        DynamicProgrammingSolver refSolver(DynamicProgrammingSolver::Strategy::DP_2D);
        BFProfit = refSolver.solve(pallets, capacity, dummyChosen);
    }

    // -------- 2D Dynamic Programming --------
    std::vector<int> chosenDP2D;
    DynamicProgrammingSolver DP2DSolver(DynamicProgrammingSolver::Strategy::DP_2D);

    auto start = std::chrono::high_resolution_clock::now();
    int DP2DProfit = DP2DSolver.solve(pallets, capacity, chosenDP2D);
    auto end = std::chrono::high_resolution_clock::now();
    double DP2DTime = std::chrono::duration<double, std::milli>(end - start).count();
    double DP2DAccuracy = BFProfit > 0 ? 100.0 * DP2DProfit / BFProfit : -1;

    out << "2DDP," << datasetNumber << "," << DP2DTime << "," << DP2DProfit << "," << BFProfit << "," << DP2DAccuracy << "\n";

    // -------- 1D Dynamic Programming --------
    std::vector<int> chosenDP1D;
    DynamicProgrammingSolver DP1DSolver(DynamicProgrammingSolver::Strategy::DP_1D);

    start = std::chrono::high_resolution_clock::now();
    int DP1DProfit = DP1DSolver.solve(pallets, capacity, chosenDP1D);
    end = std::chrono::high_resolution_clock::now();
    double DP1DTime = std::chrono::duration<double, std::milli>(end - start).count();
    double DP1DAccuracy = BFProfit > 0 ? 100.0 * DP1DProfit / BFProfit : -1;

    out << "1DDP," << datasetNumber << "," << DP1DTime << "," << DP1DProfit << "," << BFProfit << "," << DP1DAccuracy << "\n";

    // -------- DP with Hash Map --------
    std::vector<int> chosenDPHash;
    DynamicProgrammingSolver DPHashSolver(DynamicProgrammingSolver::Strategy::DP_HASH);

    start = std::chrono::high_resolution_clock::now();
    int DPHashProfit = DPHashSolver.solve(pallets, capacity, chosenDPHash);
    end = std::chrono::high_resolution_clock::now();
    double DPHashTime = std::chrono::duration<double, std::milli>(end - start).count();
    double DPHashAccuracy = BFProfit > 0 ? 100.0 * DPHashProfit / BFProfit : -1;

    out << "HashMapDP," << datasetNumber << "," << DPHashTime << "," << DPHashProfit << "," << BFProfit << "," << DPHashAccuracy << "\n";

    // -------- Greedy Approximation --------
    std::vector<int> chosenGreedy;
    GreedySolver greedySolver;

    start = std::chrono::high_resolution_clock::now();
    int greedyProfit = greedySolver.solve(pallets, capacity, chosenGreedy);
    end = std::chrono::high_resolution_clock::now();
    double greedyTime = std::chrono::duration<double, std::milli>(end - start).count();
    double greedyAccuracy = BFProfit > 0 ? 100.0 * greedyProfit / BFProfit : -1;

    out << "Greedy," << datasetNumber << "," << greedyTime << "," << greedyProfit << "," << BFProfit << "," << greedyAccuracy << "\n";

    // -------- ILP Solver --------
    std::vector<int> chosenILP;
    ILPSolver integerLPSolver;

    start = std::chrono::high_resolution_clock::now();
    int ILPProfit = integerLPSolver.solve(pallets, capacity, chosenILP);
    end = std::chrono::high_resolution_clock::now();
    double ILPTime = std::chrono::duration<double, std::milli>(end - start).count();
    double ILPAccuracy = BFProfit > 0 ? 100.0 * ILPProfit / BFProfit : -1;

    out << "ILPGLPK," << datasetNumber << "," << ILPTime << "," << ILPProfit << "," << BFProfit << "," << ILPAccuracy << "\n";

    // -------- Genetic Algorithm --------
    std::vector<int> chosenGenetic;
    GeneticSolver geneticSolver;

    start = std::chrono::high_resolution_clock::now();
    int geneticProfit = geneticSolver.solve(pallets, capacity, chosenGenetic);
    end = std::chrono::high_resolution_clock::now();
    double geneticTime = std::chrono::duration<double, std::milli>(end - start).count();
    double geneticAccuracy = BFProfit > 0 ? 100.0 * geneticProfit / BFProfit : -1;

    out << "Genetic," << datasetNumber << "," << geneticTime << "," << geneticProfit << "," << BFProfit << "," << geneticAccuracy << "\n";

    out.close();
    std::cout << "Analysis completed and saved to 'algorithms_results.csv'.\n";
}