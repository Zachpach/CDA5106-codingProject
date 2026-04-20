//
// Created by zfuser on 4/17/26.
//

#include "bitCounter.h"

#include <algorithm>

bitCounter::bitCounter(int bits) {
    maxValue = (1 << bits) - 1;
    value = maxValue / 2 + 1;
}

bitCounter::bitCounter(int bits, int startValue) {
    maxValue = (1 << bits) - 1;
    value = startValue;
}

int bitCounter::getValue() const {
    return value;
}

void bitCounter::increment() {
    value = std::min(maxValue, value + 1);
}

void bitCounter::decrement() {
    value = std::max(0, value - 1);
}

CounterPredictions bitCounter::getPrediction() const {
    CounterPredictions prediction;
    if (value >= ((maxValue + 1) / 2)) {
        prediction = Taken;
    } else {
        prediction = NotTaken;
    }
    return prediction;
}

bool bitCounter::compareActual(CounterPredictions actual) {
    const bool result = getPrediction() == actual;

    if (actual == Taken) {
        increment();
    } else {
        decrement();
    }

    return result;
}
