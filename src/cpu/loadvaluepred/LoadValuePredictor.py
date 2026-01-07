from m5.params import *
from m5.SimObject import SimObject


class LoadClassificationTable(SimObject):
    type = "LoadClassificationTable"
    cxx_class = "gem5::LoadClassificationTable"
    cxx_header = "cpu/loadvaluepred/load_classification_table.hh"

    numEntries = Param.Unsigned(256, "Number of entries in the LCT.")


class ConstantVerficiationUnit(SimObject):
    type = "ConstantVerficiationUnit"
    cxx_class = "gem5::ConstantVerficiationUnit"
    cxx_header = "cpu/loadvaluepred/constant_verification_unit.hh"

    numEntries = Param.Unsigned(256, "Number of entries in the CVU.")


class LVPT(SimObject):
    type = "LVPT"
    cxx_class = "gem5::LVPT"
    cxx_header = "cpu/loadvaluepred/lvp_table.hh"

    numEntries = Param.Unsigned(1024, "Number of entries in the LVPT.")


class LVPU(SimObject):
    type = "LVPU"
    cxx_class = "gem5::LVPU"
    cxx_header = "cpu/loadvaluepred/lvp_unit.hh"

    LCT = Param.LoadClassificationTable(LoadClassificationTable(), "LCT")
    CVU = Param.ConstantVerficiationUnit(ConstantVerficiationUnit(), "CVU")
    LVPT = Param.LVPT(LVPT(), "LVPT")
