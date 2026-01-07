#ifndef __CPU_LOADVALUEPRED_LOAD_CLASSIFICATION_TABLE_HH__
#define __CPU_LOADVALUEPRED_LOAD_CLASSIFICATION_TABLE_HH__

#include "sim/sim_object.hh"
#include "base/types.hh"
#include "base/sat_counter.hh"
#include "base/logging.hh"
#include "math.h"
#include <vector>

namespace gem5 {

struct LoadClassificationTableParams;

// namespace load_value_pred {

/** The load classification table (LCT) is a 256-entry directly-mapped table (indexed by the lower
    8 bits of the instruction's address) that stores a 2-bit saturating counter for a load instruction.
    The counter represents how predictable the load's value is:
        0, 1: not predictable
        2: predictable
        3: constant
*/
class LoadClassificationTable : public SimObject {
    public:
        typedef LoadClassificationTableParams Params;
        LoadClassificationTable(const Params &params);
        // ~LoadClassificationTable();

        /** Given an instruction address, returns the counter associated with that address. */
        uint8_t predict(ThreadID tid, Addr pc);

        /** Updates the saturating counter corresponding to an instruction address, where a correctly
            predicted value for the load increments the counter and an incorrectly predicted value
            decrements the counter. */
        uint8_t update(ThreadID tid, Addr pc, bool prediction);

    private:
        uint16_t getAddr(Addr pc);
        std::vector<SatCounter8> counters;
        std::vector<ThreadID> counterThreads;
        uint16_t numEntries;
        uint16_t mask;
    };
// } // namespace load_value_pred
} // namespace gem5

#endif // __CPU_LOADVALUEPRED_LOAD_CLASSIFICATION_TABLE_HH__
