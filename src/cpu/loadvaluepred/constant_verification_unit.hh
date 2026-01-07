#ifndef __CPU_LOADVALUEPRED_CONSTANT_VERIFICATION_UNIT_HH__
#define __CPU_LOADVALUEPRED_CONSTANT_VERIFICATION_UNIT_HH__

#include "sim/sim_object.hh"
#include "base/types.hh"
#include <vector>

namespace gem5 {

struct ConstantVerficiationUnitParams;

struct CVU_entry {
    ThreadID threadid;
    Addr data_address;
    // uint16_t LVPT_address;
};

/** The constant verification unit (CVU) is a CAM (content-addressable memory) that stores a combined "address"
    of a constant load instruction's data address (the address in MM that it's accessing) + the lower bits of the
    instruction address. The CAM is accessed for load instructions classified as constant, where if an instruction
    finds its corresponding CAM entry, it knows that the value in the LVPT is safe to use.
    The CVU is accessed only after the pipeline computes the load address and retrieves the data from MM -- thus, the
    CVU acts as a "check" afterwards, because if there's no CVU entry for an instruction, it means that some recent
    store to this same data address invalidated the CVU entry and the instruction should be demoted to "predictable"
    instead of "constant".
*/
class ConstantVerficiationUnit : public SimObject {
    public:
        typedef ConstantVerficiationUnitParams Params;
        ConstantVerficiationUnit(const Params &p);
        // ~ConstantVerficiationUnit();

        bool find(ThreadID tid, Addr data_addr);
        void insert(ThreadID tid, Addr data_addr);
        void resetOnStore(ThreadID tid, Addr data_addr);

    protected:
        uint16_t numEntries;
        std::vector<CVU_entry> CVU_table;

    };

} // namespace gem5

#endif // __CPU_LOADVALUEPRED_CONSTANT_VERIFICATION_UNIT_HH__
