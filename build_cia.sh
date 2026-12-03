#!/bin/bash
# Run AFTER `make`. Needs makerom and bannertool on your PATH.
set -e
make
bannertool makebanner -i meta/banner.png -a meta/audio.wav -o build/banner.bnr
bannertool makesmdh -s "3DS Stuff" -l "3D Alignment Tool" -p "Liam" -i meta/icon.png -o build/icon.icn
makerom -f cia -o 3dsstuff.cia -elf 3dsstuff.elf -rsf meta/app.rsf \
        -icon build/icon.icn -banner build/banner.bnr -exefslogo -desc app:4 -target t
echo "Built 3dsstuff.cia"
