#include "/root/gem5/src/cpu/loadvaluepred/constant_verification_unit.hh"
#include "params/ConstantVerficiationUnit.hh"
#include "enums.hh"

namespace gem5 {
// namespace load_value_pred {

ConstantVerficiationUnit::ConstantVerficiationUnit(const Params &params)
    : SimObject(params),
    numEntries(params.numEntries),
    CVU_table(numEntries)
{
    // honestly this might be unneeded but here we are
    if (!(numEntries && !(numEntries & (numEntries - 1)))) {
        fatal("Specified number of CVU entries is not a power of 2.");
    }
}

bool ConstantVerficiationUnit::find(ThreadID tid, Addr data_addr) {
    for (auto item: CVU_table) {
        if (item.threadid == tid && item.data_address == data_addr) {
            return true;
        }
    }
    return false;
}

void ConstantVerficiationUnit::insert(ThreadID tid, Addr data_addr) {
    struct CVU_entry new_entry;
    new_entry.threadid = tid;
    new_entry.data_address = data_addr;
    // new_entry.LVPT_address = LVPT_addr;

    // for now just kick out the oldest inserted
    // TODO: implement random? or something? some replacement policy
    if (CVU_table.size() == numEntries) {
        CVU_table.erase(CVU_table.begin());
    }
    CVU_table.push_back(new_entry);
}

void ConstantVerficiationUnit::resetOnStore(ThreadID tid, Addr data_addr) {
    auto it = CVU_table.begin();
    while (it != CVU_table.end()) {
        // doesn't matter which thread it comes from ??
        // also I think we'll always be simulating gem5 with 1 thread so this doesn't really matter...
        if ((*it).data_address == data_addr) { 
            it = CVU_table.erase(it);
            if (it != CVU_table.end()) {
                return;
            }
        }
        it++;
    }
}

// }
} // gem5
