#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
if [[ -f .venv/bin/activate ]]; then source .venv/bin/activate; fi
python scripts/prepare-tesla-asset.py
cmake -S simulator -B simulator/build -G Ninja
cmake --build simulator/build --parallel "${JOBS:-4}"
case "${1:-run}" in
 test) ctest --test-dir simulator/build --output-on-failure ;;
 mood) cd simulator/build; exec ./smarthus_sim --mood ;;
 heat) cd simulator/build; exec ./smarthus_sim --heat ;;
 tesla) cd simulator/build; exec ./smarthus_sim --tesla ;;
 run) cd simulator/build; exec ./smarthus_sim ;;
 *) echo "Usage: bash scripts/dev-ui.sh [run|test|tesla|heat|mood]" >&2; exit 2 ;;
esac
