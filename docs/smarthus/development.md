# Development

On macOS, clone the fork and add upstream:
```sh
git clone https://github.com/SnorriHEngen/smarthus-panel.git
cd smarthus-panel
git remote add upstream https://github.com/Keralots/TouchDeck.git
python3 -m venv .venv
source .venv/bin/activate
python -m pip install platformio==6.1.19
pio run -e jc3248w535
```
Do not run concurrent builds in one checkout. The toolchain is selected in platformio.ini. The build artifact is .pio/build/jc3248w535/firmware.bin. Record commit SHA, size and SHA256. The initial build must be tested on a Mac and CI; compatibility is not yet verified.

Before any approved flash: export configuration privately, confirm device/board and serial port, retain original full flash backup and known-good firmware. For baseline testing use one designated panel. Verify boot, WiFi reconnect, HA authentication, three light toggles, dimming, external state sync, touch, navigation, restart persistence and recovery. Never publish exports or serial logs with secrets. Do not erase flash or change partitions as part of routine OTA.

Use feature branches and PRs to this fork. Review upstream changes in dedicated integration branches; preserve attribution and avoid automatic merges. CI builds only, no deployment. Simulator and fleet OTA are future work.

## Tesla mock preview

Install `Pillow==11.3.0` in the development venv and run `python scripts/prepare-tesla-asset.py` before a local firmware build. CI prepares the image automatically. `bash scripts/dev-ui.sh tesla` opens the landscape simulator. On the panel, select landscape and create an always-visible tiles page named `Tesla Preview` with no frames. All four controls use synthetic state only; no HA commands are sent. The image is the generic Model Y illustration from the existing mobile dashboard, not a household screenshot.

## Heat pump preview

Run `bash scripts/dev-ui.sh heat` for synthetic state. On firmware use portrait, an always-visible tiles page named `Heat Pump Preview`, one climate entity and no frames. Vertical drag sets temperature on release; power selects heat/off; fan cycles reported fan modes. No household IDs are embedded. Verify real device limits, mode ordering and state feedback before deployment.
