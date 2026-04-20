//
// Created by zfuser on 4/17/26.
//

#ifndef CODINGPROJECT_BITCOUNTER_H
#define CODINGPROJECT_BITCOUNTER_H


enum CounterPredictions {
    NotTaken,
    Taken,
};


class bitCounter {
public:
    int value;
    int maxValue;

    void increment();

    void decrement();

    bitCounter(int bits);

    bitCounter(int bits, int startValue);

    int getValue() const;

    CounterPredictions getPrediction() const;

    /**
     *
     * @param actual The actual branch the instruction took
     * @return If the predictor was correct
     */
    bool compareActual(CounterPredictions actual);
};


#endif //CODINGPROJECT_BITCOUNTER_H
