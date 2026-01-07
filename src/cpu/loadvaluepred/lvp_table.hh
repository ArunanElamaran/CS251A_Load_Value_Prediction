#ifndef __CPU_LOADVALUEPRED_LVP_TABLE_HH__
#define __CPU_LOADVALUEPRED_LVP_TABLE_HH__

#include "sim/sim_object.hh"
#include "base/types.hh"
#include "base/logging.hh"
#include "math.h"

namespace gem5 {

struct LVPTParams;

struct LVPT_entry {
    ThreadID threadid;
    uint16_t LVPT_index;
    RegVal value;
    bool valid;
};

// namespace load_value_pred {

class LVPT : public SimObject {
    public:
        typedef LVPTParams Params;
        LVPT(const Params &p);
        // ~LVPT();

        /** Used to check whether the LVPT stores the most recent load value for this instruction. */
        bool isValid(ThreadID tid, Addr pc);

        RegVal getValue(ThreadID tid, Addr pc);

        void update(ThreadID tid, Addr pc, RegVal value);

        uint16_t getLVPTindex(Addr pc);

        uint16_t getNumEntries();

    protected:
        uint16_t numEntries;
        std::vector<LVPT_entry> LVP_table;
        uint16_t mask;
    };
// } // namespace load_value_pred
} // namespace gem5

#endif // __CPU_LOADVALUEPRED_LVP_TABLE_HH__
