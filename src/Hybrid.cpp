//
// Created by zfuser on 4/17/26.
//

#include "Hybrid.h"

#include <cstdlib>
#include <iostream>


Hybrid::Hybrid() {

}

void Hybrid::startSimulation(int argc, char *argv[]) {

    if (argc <= 6) {
        std::perror("ERROR - NOT ENOUGH ARGUMENTS");
        exit(EXIT_FAILURE);
    }


    k = atoi(argv[2]);
    int m1 = atoi(argv[3]);
    int n = atoi(argv[4]);
    int m2 = atoi(argv[5]);
    std::string trace = argv[6];

    std::cout << "k = " << k << std::endl;
    std::cout << "m1 = " << m1 << std::endl;
    std::cout << "n = " << n << std::endl;
    std::cout << "m2 = " << m2 << std::endl;
    std::cout << "trace = " << trace << std::endl;


}

void Hybrid::simulatePrediction(uint64 addr, CounterPredictions isTaken) {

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
    return addr;
}

void Hybrid::generateTable(int indexBits) {
    int size = 1 << indexBits;
    table = std::vector<bitCounter>(size, bitCounter(3));
}

void Hybrid::printTable() {
    for (int i = 0; i < table.size(); ++i) {
        std::cout << i << "\t" << table[i].getValue() << std::endl;
    }
}

