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

The simulator now mounts the portable RoomView with three synthetic lights. Click to toggle and drag sliders to dim. Press S to save panel-screenshot.bmp in the working directory. Run `ctest --test-dir simulator/build --output-on-failure` for model tests. The shared header is not yet mounted by firmware; hardware integration and automated pointer tests remain pending. Keep screenshots outside Git.

## Agent workflow

From repository root, run `bash scripts/dev-ui.sh test` (headless SDL dummy driver) or `bash scripts/dev-ui.sh` (interactive). The headless test clicks the first light twice, clicks its slider and checks mock state. It writes `simulator/build/panel-smoke.bmp`. Inspect the image after layout changes. These checks are not pixel regression tests and do not exercise firmware or live HA. Headless execution is pending local verification.
