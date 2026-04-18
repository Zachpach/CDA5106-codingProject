#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

typedef unsigned long long int llu;

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) < (b) ? (b) : (a))


enum CounterStates {
    STRONGLY_NOT_TAKEN = 0,
    WEAKLY_NOT_TAKEN = 1,
    WEAKLY_TAKEN = 2,
    STRONGLY_TAKEN = 3,
};

unsigned globalHistory = 0;
int totalPredictions = 0;
int missPredictions = 0;

llu bitMaskBuilder(int bitCount);

void printTable(enum CounterStates *table, int tableSize);

char *enumToString(enum CounterStates enumVal);

void updateCounter(enum CounterStates *enumVel, bool isTaken);

/**
 * Generate table index from the addr and history
 *
 * @param addr address in PC counter
 * @param M number of bits in table index
 * @param N number of bit in history
 * @param history current global history
 * @return
 */
llu generateTableIndex(llu addr, int M, int N, unsigned history) {
    // ignore thr first 2 bits as they are always zero
    addr = addr >> 2;

    llu first = history << (M - N);
    llu second = addr & bitMaskBuilder(M);

    llu tbIndex = first ^ second;

    if (tbIndex >= (1<<M)) {
        perror("ERROR - INDEX OUT OF BOUND");
        exit(EXIT_FAILURE);
    }

    return tbIndex;
}

/**
 * Simulate a gshare branch predictor
 *
 * @param table of 2 bit counters
 * @param addr address in PC counter
 * @param isTaken branch taken or not
 * @param M number of bits in table index
 * @param N number of bit in history
 */
void simulatePrediction(enum CounterStates *table, llu addr, const bool isTaken, const int M, const int N) {

    llu tableIndex = generateTableIndex(addr, M, N, globalHistory);


    if (isTaken && (table[tableIndex] == STRONGLY_NOT_TAKEN || table[tableIndex] == WEAKLY_NOT_TAKEN)) {
        missPredictions++;
    }
    if (!isTaken && (table[tableIndex] == STRONGLY_TAKEN || table[tableIndex] == WEAKLY_TAKEN)) {
        missPredictions++;
    }

    updateCounter(&table[tableIndex], isTaken);

    // updates global history
    // shift right and add bit to end based on isTaken
    globalHistory >>= 1;
    globalHistory |= (isTaken << N)>>1;
}


int main(int argc, char *argv[]) {
    if (argc < 5) {
        perror("ERROR - NOT ENOUGH ARGUMENTS\n");
        return EXIT_FAILURE;
    }

    // parse arguments
    const int GPB = atoi(argv[2]); // M
    const int RB = atoi(argv[3]); // N
    char *fileName = argv[4];

    if (GPB < RB) {
        perror("ERROR - INVALID INPUT [RB(N) can not be greater than GPB(M)]\n");
        return EXIT_FAILURE;
    }

    // build table
    int tableSize = 1 << GPB;
    enum CounterStates gshareTable[tableSize];

    for (int i = 0; i < tableSize; ++i) {
        gshareTable[i] = WEAKLY_TAKEN;
    }

    //open file
    FILE *traceFile = fopen(fileName, "r");
    if (traceFile == NULL) {
        perror("ERROR - UNABLE TO OPEN FILE\n");
        return EXIT_FAILURE;
    }

    // reead file
    llu addr;
    char taken;
    while (!feof(traceFile)) {
        // Read address and is taken
        fscanf(traceFile, "%llx %c\n", &addr, &taken);

        // printf(">> %llx %c \n", addr, taken);
        simulatePrediction(gshareTable, addr, taken == 't', GPB, RB);
        totalPredictions++;
    }

    // output result
    double missPredictionRate = (double) missPredictions / (double) totalPredictions;
    printf("%d %d %lf\n", GPB, RB, missPredictionRate);

    // close file
    fclose(traceFile);
}


/**
 *  Translates an enum to a string
 *
 * @param enumVal 2 bit counter values
 * @return String value of the enum
 */
char *enumToString(enum CounterStates enumVal) {
    switch (enumVal) {
        case STRONGLY_NOT_TAKEN: return "STRONGLY_NOT_TAKEN";
        case WEAKLY_NOT_TAKEN: return "WEAKLY_NOT_TAKEN";
        case WEAKLY_TAKEN: return "WEAKLY_TAKEN";
        case STRONGLY_TAKEN: return "STRONGLY_TAKEN";
        default: return "UNKNOWN";
    }
}

/**
 * Unpdates the enum based on if the branch was taken
 * Adds 1 if taken
 * Subtracts 1 if not taken
 *
 * @param enumVel pointer to enum that will be updated
 * @param isTaken if branch was taken
 */
void updateCounter(enum CounterStates *enumVel, bool isTaken) {
    int8_t val = enumVel[0];
    if (isTaken) {
        val++;
        val = MIN(STRONGLY_TAKEN, val);
    } else {
        val--;
        val = MAX(STRONGLY_NOT_TAKEN, val);
    }
    enumVel[0] = (enum CounterStates) val;
}

/**
 * For debug purpose, prints the table
 *
 * @param table table of 2 bit counters
 * @param tableSize size of the table
 */
void printTable(enum CounterStates *table, int tableSize) {
    printf("Table [%d]\n", tableSize);
    for (int i = 0; i < tableSize; ++i) {
        printf("%d:\t %s\n", i, enumToString(table[i]));
    }
}

/**
 * Build bit mask at a specific size
 *
 * @param bitCount number of bits in the mask
 * @return bitmask
 */
llu bitMaskBuilder(int bitCount) {
    llu mask = 0;
    for (int i = 0; i < bitCount; ++i) {
        mask <<= 1;
        mask |= 1;
    }
    return mask;
}
