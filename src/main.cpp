//
// Created by zfuser on 4/17/26.
//
// Simulation for a gshare and

#include <iostream>
#include <ostream>

#include "BiModel.h"
#include "bitCounter.h"
#include "GShare.h"
#include "Hybrid.h"

typedef unsigned long long int uint64;

const std::string BIMODEL_NAME = "bimodel";
const std::string GSHARE_NAME = "gshare";
const std::string HYBRID_NAME = "hybrid";

int main(int argc, char *argv[]) {
    std::string predictorModel = argv[1];

    if (predictorModel == BIMODEL_NAME) {
        BiModel branchPredictor;
        branchPredictor.startSimulation(argc, argv);

    } else if (predictorModel == GSHARE_NAME) {
        GShare branchPredictor;
        branchPredictor.startSimulation(argc, argv);

    }else if (predictorModel == HYBRID_NAME) {
        Hybrid branchPredictor;
        branchPredictor.startSimulation(argc, argv);

    } else {
        std::cout << "Unknown predictor model: " << predictorModel << std::endl;
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
