//
// Created by zfuser on 4/17/26.
//
// This is a simulator for a gshare branch predictor

#ifndef CODINGPROJECT_GSHARE_H
#define CODINGPROJECT_GSHARE_H
#include <vector>

#include "bitCounter.h"

typedef unsigned long long int uint64;

class GShare {

    std::vector<bitCounter> table;
    unsigned globalHistory = 0;

    int totalPredictions = 0;
    int missPredictions = 0;

    int m;
    int n;


    uint64 generateTableIndex(uint64 addr) const;
    void generateTable(int indexBits);
    void simulatePrediction(uint64 addr,CounterPredictions isTaken);

    void printTable();

    static uint64 generateBitMask(int bits) {
        uint64 mask = 0;
        for (int i = 0; i < bits; ++i) {
            mask <<= 1;
            mask |= 1;
        }
        return mask;
    }

public:
    GShare(int argc, char *argv[]);



    int getTotalPredictions() const;
    int getMissedPredictions() const;
};



#endif //CODINGPROJECT_GSHARE_H
