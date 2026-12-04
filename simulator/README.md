# Native simulator bootstrap

Requires CMake, Ninja, C/C++ compiler and SDL2. On macOS the default framework location is ~/smarthus-panel/deps/SDL2.framework; override SDL2_FRAMEWORK_DIR if needed. LVGL v9.5.0 is fetched at configure time.

From the repository root:

```sh
source .venv/bin/activate
cmake -S simulator -B simulator/build -G Ninja
cmake --build simulator/build
./simulator/build/smarthus_sim
```

Expected: 480x320 window with a checkable test button. Close the window to exit. No real HA access, no firmware deployment. This is a standalone LVGL smoke test, not yet the TouchDeck UI or shared room components. Local Intel Mac build and visual verification are pending.
