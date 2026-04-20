//
// Created by zfuser on 4/17/26.
//

#ifndef CODINGPROJECT_BIMODEL_H
#define CODINGPROJECT_BIMODEL_H

#include <vector>

#include "bitCounter.h"


typedef unsigned long long int uint64;

class BiModel {
public:
    std::vector<bitCounter> table;

    int totalPredictions = 0;
    int missPredictions = 0;

    int m = 0;


    static uint64 generateBitMask(int bits) {
        uint64 mask = 0;
        for (int i = 0; i < bits; ++i) {
            mask <<= 1;
            mask |= 1;
        }
        return mask;
    }


    BiModel();

    void startSimulation(int argc, char *argv[]);

    void simulatePrediction(uint64 addr, CounterPredictions isTaken);

    uint64 generateTableIndex(uint64 addr) const;

    void generateTable(int indexBits);

    void printTable();
};


#endif //CODINGPROJECT_BIMODEL_H
