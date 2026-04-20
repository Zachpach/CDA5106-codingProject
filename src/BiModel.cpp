//
// Created by zfuser on 4/17/26.
//

#include "BiModel.h"

#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>


BiModel::BiModel() {
    //do nothing
}

void BiModel::startSimulation(int argc, char *argv[]) {
    if (argc <= 3) {
        std::perror("ERROR - NOT ENOUGH ARGUMENTS");
        exit(EXIT_FAILURE);
    }


    // get arg vals
    // argv[0] is not needed
    // m = atoi(argv[2]);
    // std::string trace = argv[3];
    //
    // std::cout << "m = " << m << std::endl;
    // std::cout << "trace = " << trace << std::endl;

    // sets up table
    generateTable(m);

    //open FIle
    std::ifstream traceFile(trace);

    if (!traceFile.is_open()) {
        std::cerr << "ERROR - unable to open file: " << trace << std::endl;
        exit(EXIT_FAILURE);
    }

    // read File
    uint64 addr;
    char taken;
    while (traceFile >> std::hex >> addr >> taken) {
        // use addr and taken

        auto takenState = static_cast<CounterPredictions>(taken == 't');
        simulatePrediction(addr, takenState);
        totalPredictions++;
    }



    double missPredictionRate = 100 * ((double) missPredictions / (double) totalPredictions);

    std::cout << "number of predictions:        " << totalPredictions << std::endl;
    std::cout << "number of mispredictions:     " << missPredictions << std::endl;
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "misprediction rate:       " << missPredictionRate << "%" << std::endl;
    std::cout << "FINAL BIMODAL CONTENTS" << std::endl;

    printTable();
}

void BiModel::simulatePrediction(uint64 addr, CounterPredictions isTaken) {
    uint64 tableIndex = generateTableIndex(addr);

    if (!table[tableIndex].compareActual(isTaken)) {
        missPredictions++;
    }
}

uint64 BiModel::generateTableIndex(uint64 addr) const {
    // ignore thr first 2 bits as they are always zero
    addr = addr >> 2;

    // get n chunk
    uint64 tbIndex = addr & generateBitMask(m);

    if (tbIndex >= (1 << m)) {
        std::perror("ERROR - INDEX OUT OF BOUND");
        exit(EXIT_FAILURE);
    }

    return tbIndex;
}


void BiModel::printTable() {
    for (int i = 0; i < table.size(); ++i) {
        std::cout << i << "\t" << table[i].getValue() << std::endl;
    }
}

void BiModel::generateTable(int indexBits) {
    int size = 1 << indexBits;
    table = std::vector<bitCounter>(size, bitCounter(3));
}
