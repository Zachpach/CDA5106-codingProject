//
// Created by zfuser on 4/17/26.
//

#include "GShare.h"

#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>


GShare::GShare() {
    //do nothing
}

void GShare::startSimulation(int argc, char *argv[]) {
    if (argc <= 4) {
        std::perror("ERROR - NOT ENOUGH ARGUMENTS");
        exit(EXIT_FAILURE);
    }

    // get arg vals
    // argv[0] is not needed
    m = atoi(argv[2]);
    n = atoi(argv[3]);
    std::string trace = argv[4];
    //
    // std::cout << "m = " << m << std::endl;
    // std::cout << "n = " << n << std::endl;
    // std::cout << "trace = " << trace << std::endl;

    if (m < n) {
        std::cerr << "ERROR - INVALID INPUT [N can not be greater than M]\n" << std::endl;
        exit(EXIT_FAILURE);
    }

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
    std::cout << "FINAL GSHARE CONTENTS" << std::endl;

    printTable();
}

void GShare::simulatePrediction(uint64 addr, CounterPredictions isTaken) {
    uint64 tableIndex = generateTableIndex(addr);

    if (!table[tableIndex].compareActual(isTaken)) {
        missPredictions++;
    }

    updateGlobalHistory(isTaken);
}

void GShare::updateGlobalHistory(CounterPredictions isTaken) {
    globalHistory >>= 1;
    globalHistory |= (isTaken << n) >> 1;
}

uint64 GShare::generateTableIndex(uint64 addr) const {
    // ignore thr first 2 bits as they are always zero
    addr = addr >> 2;

    // get n chunk
    uint64 addrNChunk = addr & generateBitMask(n);
    uint64 NChunk = addrNChunk ^ globalHistory;

    // m-n chunk
    uint64 M_NChunk = addr & (generateBitMask(m - n) << n);

    uint64 tbIndex = M_NChunk | NChunk;

    if (tbIndex >= (1 << m)) {
        std::perror("ERROR - INDEX OUT OF BOUND");
        exit(EXIT_FAILURE);
    }

    return tbIndex;
}

void GShare::generateTable(int indexBits) {
    int size = 1 << indexBits;
    table = std::vector<bitCounter>(size, bitCounter(3));
}

void GShare::printTable() {
    for (int i = 0; i < table.size(); ++i) {
        std::cout << i << "\t" << table[i].getValue() << std::endl;
    }
}
