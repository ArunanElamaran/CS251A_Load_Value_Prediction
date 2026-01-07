#! /bin/bash

compile_rm () {
    rm -f /root/gem5/build/X86/params/ConstantVerficiationUnit.hh && \
    rm -f /root/gem5/build/X86/params/LVPT.hh && \
    rm -f /root/gem5/build/X86/params/LVPU.hh && \
    rm -f /root/gem5/build/X86/params/LoadClassificationTable.hh && \
    rm -f /root/gem5/final_project/output.txt && \
    scons build/X86/gem5.opt -j 9 > /root/gem5/final_project/output.txt 2>&1
}

compile () {
    rm -f /root/gem5/final_project/output.txt && \
    scons build/X86/gem5.opt -j 9 > /root/gem5/final_project/output_compile.txt 2>&1
}

compile
