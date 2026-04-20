//
// Created by zfuser on 4/17/26.
//

#include "Hybrid.h"

#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>


Hybrid::Hybrid() {

}

void Hybrid::startSimulation(int argc, char *argv[]) {

    if (argc <= 6) {
        std::perror("ERROR - NOT ENOUGH ARGUMENTS");
        exit(EXIT_FAILURE);
    }


    k = atoi(argv[2]);          // Table bits for Chooser
    int m1 = atoi(argv[3]);     // Table bits for Gshare
    int n = atoi(argv[4]);      // global history bits for Gshare
    int m2 = atoi(argv[5]);     // Table bits for Bimodel
    std::string trace = argv[6];

    // std::cout << "k = " << k << std::endl;
    // std::cout << "m1 = " << m1 << std::endl;
    // std::cout << "n = " << n << std::endl;
    // std::cout << "m2 = " << m2 << std::endl;
    // std::cout << "trace = " << trace << std::endl;

    // create chooser table
    generateTable(k);

    // initialize gshare
    gShare.m = m1;
    gShare.n = n;
    gShare.generateTable(gShare.m);

    // initialize Bimodel
    biModel.m = m2;
    biModel.generateTable(biModel.m);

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


    missPredictions = gShare.missPredictions + biModel.missPredictions;
    double missPredictionRate = 100 * ((double) missPredictions / (double) totalPredictions);

    std::cout << "number of predictions:        " << totalPredictions << std::endl;
    std::cout << "number of mispredictions:     " << missPredictions << std::endl;
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "misprediction rate:       " << missPredictionRate << "%" << std::endl;

    std::cout << "FINAL CHOOSER CONTENTS" << std::endl;
    printTable();

    std::cout << "FINAL GSHARE CONTENTS" << std::endl;
    gShare.printTable();

    std::cout << "FINAL BIMODAL CONTENTS" << std::endl;
    biModel.printTable();
}

void Hybrid::simulatePrediction(uint64 addr, CounterPredictions isTaken) {
    uint64 tableIndex = generateTableIndex(addr);

    bitCounter& choosingCounter = table[tableIndex];
    // bool predictorPicker = choosingCounter.getValue() >= ((choosingCounter.maxValue + 1) / 2);

    CounterPredictions gSharePrediction = gShare.table[gShare.generateTableIndex(addr)].getPrediction();
    CounterPredictions biModelPrediction = biModel.table[biModel.generateTableIndex(addr)].getPrediction();

    // runs simulation for selected predictor model
    if (choosingCounter.getValue() >= ((choosingCounter.maxValue + 1) / 2)) {
        // value is above the halfway mark use gshare
        gShare.simulatePrediction(addr, isTaken);
    } else {
        biModel.simulatePrediction(addr, isTaken);
        gShare.updateGlobalHistory(isTaken);
    }

    // updates th chooser table
    if (gSharePrediction == isTaken && biModelPrediction != isTaken) {
        choosingCounter.increment();
    } else if (gSharePrediction != isTaken && biModelPrediction == isTaken) {
        choosingCounter.decrement();
    }

}

uint64 Hybrid::generateTableIndex(uint64 addr) const {
    // ignore thr first 2 bits as they are always zero
    addr = addr >> 2;

    // get n chunk
    uint64 tbIndex = addr & generateBitMask(k);

    if (tbIndex >= (1 << k)) {
        std::cerr << "ERROR - INDEX OUT OF BOUND";
        exit(EXIT_FAILURE);
    }

    return tbIndex;
}

void Hybrid::generateTable(int indexBits) {
    int size = 1 << indexBits;
    table = std::vector<bitCounter>(size, bitCounter(2, 1));
}

void Hybrid::printTable() {
    for (int i = 0; i < table.size(); ++i) {
        std::cout << i << "\t" << table[i].getValue() << std::endl;
    }
}

