#include "DatasetReader.h"
#include <fstream>
#include <sstream>
#include <iostream>

void DatasetReader::loadDataset(const std::string& suffix, int& capacity, std::vector<Pallet>& pallets) {
    // Construct file paths
    std::string truckFilePath = "data/TruckAndPallets_" + suffix + ".csv";
    std::string palletFilePath = "data/Pallets_" + suffix + ".csv";
    
    // ---- Read TruckAndPallets file ----
    std::ifstream truckFile(truckFilePath);
    if(!truckFile.is_open()) {
        std::cerr << "Error opening file: " << truckFilePath << "\n";
        return;
    }

    std::string line;
    std::getline(truckFile, line);

    int expectedNumPallets = 0;

    if(std::getline(truckFile, line)) {
        std::istringstream ss(line);
        std::string capacityStr, numPalletsStr;

        std::getline(ss, capacityStr, ',');
        std::getline(ss, numPalletsStr, ',');

        try {
            capacity = std::stoi(capacityStr);
            expectedNumPallets = std::stoi(numPalletsStr);
        }

        catch (...) {
            std::cerr << "Invalid capacity or pallet number format in: " << truckFilePath << "\n";
            truckFile.close();
            return;
        }
    }

    truckFile.close();

    // ---- Read Pallets file ----
    std::ifstream palletFile(palletFilePath);
    if(!palletFile.is_open()) {
        std::cerr << "Error opening file: " << palletFilePath << "\n";
        return;
    }

    std::getline(palletFile, line);

    int actualNumPallets = 0;

    while(std::getline(palletFile, line)) {
        std::istringstream ss(line);
        std::string idStr, weightStr, profitStr;

        std::getline(ss, idStr, ',');
        std::getline(ss, weightStr, ',');
        std::getline(ss, profitStr, ',');

        try {
            int id = std::stoi(idStr);
            int weight = std::stoi(weightStr);
            int profit = std::stoi(profitStr);
            pallets.emplace_back(id, weight, profit);
            actualNumPallets++;
        }

        catch (...) {
            std::cerr << "Invalid pallet data format in: " << palletFilePath << "\n";
            palletFile.close();
            return;
        }
    }

    palletFile.close();

    if (actualNumPallets != expectedNumPallets) {
        std::cerr << "Warning: Number of pallets in " << palletFilePath << " (" << actualNumPallets << ") does not match the expected number (" << expectedNumPallets << ") in " << truckFilePath << ".\n";
    }
}