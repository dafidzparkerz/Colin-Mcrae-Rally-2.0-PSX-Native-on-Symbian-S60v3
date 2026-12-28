#!/bin/bash
# var.sh NAME SCRIPT BLANK PICTURES VARS [ELF]: the phone's code in the emulator, many settings with one way there (VARS: see vars() in engine/pc/run.c). Settings in the environment as for arv.sh
cd "$(dirname "$(readlink -f "$0")")/.."; O=build/run/var_$1; mkdir -p $O; rm -f $O/*.txt; cp $2 $O/script; cp ${6:-build/rally/arm.elf} $O/arm.elf; echo "$5" > $O/vars
VARS=$O/vars FORKAT=$3 NPIC=$4 PLAIN=${PLAIN-1} CULL=${CULL-1} timeout ${LIM:-240} build/arun $O/arm.elf build/rally/disc $O/script $O > $O/stdout 2>&1
python3 -I tools/varsum.py $O $(echo "$5" | awk '{print $1}')
