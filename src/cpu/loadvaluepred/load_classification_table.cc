#include "/root/gem5/src/cpu/loadvaluepred/load_classification_table.hh"
#include "params/LoadClassificationTable.hh"
#include "enums.hh"

namespace gem5 {
// namespace branch_prediction {

LoadClassificationTable::LoadClassificationTable(const Params &params)
    : SimObject(params),
    counters(params.numEntries, SatCounter8(2)), // 256 entries of 2-bit saturating counters with initial value 0
    counterThreads(params.numEntries, 0), // 256 entries of the thread ID that's associated with each counter in counters
    numEntries(params.numEntries)
{
    if (!(numEntries && !(numEntries & (numEntries - 1)))) { // checks whether numEntries is a power of 2!
        fatal("Specified number of LCT entries is not a power of 2.");
    }

    uint16_t numMaskBits = log2(numEntries);
    for (int i = 1; i < numMaskBits; i++) {
        mask = (mask << 1) | 1;
    }
}

uint8_t LoadClassificationTable::predict(ThreadID tid, Addr pc) {
    uint8_t addr = getAddr(pc);

    // first, check whether the corresponding counters entry belong to this thread.
    // if it ISN'T, then we default classify the address as very unpredictable (counter value 0).
    if (counterThreads[addr] != tid) {
        return VERY_UNPREDICTABLE;
    }

    return counters[addr];
}

uint8_t LoadClassificationTable::update(ThreadID tid, Addr pc, bool prediction) {
    uint8_t addr = getAddr(pc);

    if (counterThreads[addr] != tid) {
        counterThreads[addr] =  tid;
        while (counters[addr] != VERY_UNPREDICTABLE) { //reset counter
            counters[addr]--;
        }
    }
    else {
        if (prediction == true) {
            counters[addr]++;
        }
        else {
            counters[addr]--;
        }
    }
    return counters[addr];
}

uint16_t LoadClassificationTable::getAddr(Addr pc) {
    return pc & mask;
}

// }
} // gem5
