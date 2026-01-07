#include "/root/gem5/src/cpu/loadvaluepred/lvp_table.hh"
#include "params/LVPT.hh"
#include "enums.hh"

namespace gem5 {
// namespace load_value_pred {

LVPT::LVPT(const Params &params)
    : SimObject(params),
    numEntries(params.numEntries),
    LVP_table(numEntries)
{
    if (!(numEntries && !(numEntries & (numEntries - 1)))) {
        fatal("Specified number of CVU entries is not a power of 2.");
    }

    uint16_t numMaskBits = log2(numEntries);
    for (int i = 1; i < numMaskBits; i++) {
        mask = (mask << 1) | 1;
    }

    // initialize each entry to be false
    for (auto item: LVP_table) {
        item.valid = false;
        item.threadid = 0;
    }
}

bool LVPT::isValid(ThreadID tid, Addr pc) {
    uint16_t LVPT_index = getLVPTindex(pc);
    if (LVP_table[LVPT_index].valid == true && LVP_table[LVPT_index].threadid == tid) {
        return true;
    }
    return false;
}

RegVal LVPT::getValue(ThreadID tid, Addr pc) {
    uint16_t LVPT_index = getLVPTindex(pc);
    return LVP_table[LVPT_index].value;
}

void LVPT::update(ThreadID tid, Addr pc, RegVal value) {
    uint16_t LVPT_index = getLVPTindex(pc);
    
    LVP_table[LVPT_index].LVPT_index = LVPT_index;
    LVP_table[LVPT_index].threadid = tid;
    LVP_table[LVPT_index].value = value;
    LVP_table[LVPT_index].valid = true;

}

uint16_t LVPT::getLVPTindex(Addr pc) {
    return pc & mask;
}

uint16_t LVPT::getNumEntries() {
    return numEntries;
}

// }
} // gem5
