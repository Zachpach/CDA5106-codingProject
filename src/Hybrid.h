//
// Created by zfuser on 4/17/26.
//

#ifndef CODINGPROJECT_BYBRID_H
#define CODINGPROJECT_BYBRID_H

#include <vector>

#include "BiModel.h"
#include "bitCounter.h"
#include "GShare.h"

typedef unsigned long long int uint64;




class Hybrid {
public:
    std::vector<bitCounter> table;

    GShare gShare;
    BiModel biModel;

    int totalPredictions = 0;
    int missPredictions = 0;

    int k = 0;

    void generateTable(int indexBits);


    void printTable();

    static uint64 generateBitMask(int bits) {
        uint64 mask = 0;
        for (int i = 0; i < bits; ++i) {
            mask <<= 1;
            mask |= 1;
        }
        return mask;
    }


    Hybrid();

    void startSimulation(int argc, char *argv[]);

    void simulatePrediction(uint64 addr, CounterPredictions isTaken);

    uint64 generateTableIndex(uint64 addr) const;
};


#endif //CODINGPROJECT_BYBRID_H
