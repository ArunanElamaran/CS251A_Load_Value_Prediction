#include "/root/gem5/src/cpu/loadvaluepred/lvp_unit.hh"
#include "params/LVPU.hh"
#include "enums.hh"

namespace gem5 {

LVPU::LVPU(const Params &params)
    : SimObject(params),
    cvu(params.CVU),
    lct(params.LCT),
    lvpt(params.LVPT)
{

}

} // gem5
