#ifndef __CPU_LOADVALUEPRED_LVPU_HH__
#define __CPU_LOADVALUEPRED_LVPU_HH__

#include "sim/sim_object.hh"
#include "base/types.hh"
#include "/root/gem5/src/cpu/loadvaluepred/constant_verification_unit.hh"
#include "/root/gem5/src/cpu/loadvaluepred/load_classification_table.hh"
#include "/root/gem5/src/cpu/loadvaluepred/lvp_table.hh"

namespace gem5 {
struct LVPUParams;

class LVPU : public SimObject {
    public:
        typedef LVPUParams Params;
        LVPU(const Params &p);

        // making these public because i don't want to create a million wrapper functions!
        ConstantVerficiationUnit* cvu;
        LoadClassificationTable* lct;
        LVPT* lvpt;

    // private:
        
    };

} // namespace gem5

#endif // __CPU_LOADVALUEPRED_LVPU_HH__
