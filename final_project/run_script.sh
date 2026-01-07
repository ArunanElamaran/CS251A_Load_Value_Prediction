#! /bin/bash

## values:
l1size='64KiB'
l2size='2MiB'
iwidth='8'
test_path='/root/gem5/final_project/stats/'
lct_entries=256
cvu_entries=256
lvpt_entries=256

simulate () {
    # $1: testbench (executable), $2: test name
    # $3: l1 size, $4: l2 size 
    cd /root/gem5/final_project
    make
    /root/gem5/build/X86/gem5.opt --debug-flags=O3CPUAll --outdir=${test_path}${1}_${2}/ \
        /root/gem5/final_project/final_se.py --cmd=/root/gem5/final_project/$1 \
        --cpu-type="DerivO3CPU" --cpu-clock="2GHz" --mem-type="DDR3_1600_8x8" \
        --caches --l1d_size=$3 --l1i_size=$3 --l2cache --l2_size=$4 \
        --lct-entries=$5 --cvu-entries=$6 --lvpt-entries=$7 
    make clean
}

# O3CPUAll
# LVP

simulate "testing" "debugging_includeSquashInst" $l1size $l2size $lct_entries $cvu_entries $lvpt_entries > /root/gem5/final_project/output_testing.txt 2>&1