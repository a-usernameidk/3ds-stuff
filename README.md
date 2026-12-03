# 3DS Stuff — 3D Alignment (prototype 0.1)

Draws a stereoscopic target on the top screen with adjustable left/right disparity.
The physical 3D slider still controls the console's real 3D strength. Visual aid only —
not a hardware repair or medical calibration tool.

Controls: D-pad L/R = offset, A = grid, B = center mark, X = reset, START = exit.

## Build
- `make` -> `3dsstuff.3dsx` (copy to `/3ds/` on the SD card)
- `./build_cia.sh` -> `3dsstuff.cia` (needs `makerom` and `bannertool` on PATH)
- Or push to GitHub: the Actions workflow builds both and uploads them as artifacts.

Status: not yet tested on hardware. Test the .3dsx before installing the .cia.
