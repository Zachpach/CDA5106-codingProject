//
// Created by zfuser on 4/17/26.
//

#ifndef CODINGPROJECT_PREDICTIONTABLE_H
#define CODINGPROJECT_PREDICTIONTABLE_H

typedef unsigned long long int uint64;

#include "bitCounter.h"

class predictionTable {

    bitCounter counterTable[];

public:
    predictionTable(int addressBits);

    bitCounter accessCounter(uint64 address);


};



#endif //CODINGPROJECT_PREDICTIONTABLE_H
