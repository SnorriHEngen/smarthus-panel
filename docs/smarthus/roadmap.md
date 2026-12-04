# Roadmap

- A: Initial source review completed; full security review pending.
- B: Project foundation, instructions and build-only CI.
- C: Build unchanged firmware, record provenance, verify on one panel.
- D: Native LVGL desktop simulator with synthetic HA adapter, screenshots and interaction tests.
- E: Controlled OTA, versioning, recovery and artifact integrity.
- F: Versioned room profiles in private household configuration; validate schema and apply through verified API.
- G: Shared UI components, themes, touch and navigation.
- H: Room dashboards; office pilot first.
- I: Security review, network isolation, staged fleet rollout.

Each phase requires evidence before claiming completion. No production rollout from CI until explicitly approved.

Future optional live simulator mode: separate explicitly selected HA adapter, mock remains default, credentials outside Git, no live calls in automated tests. Not implemented. Firmware integration of the portable room view remains pending.

## Phase D acceptance — 2026-12-04

User verified native simulator tests and physical firmware build 4187c74: all three lights toggle and dim independently, zero turns off, HA changes sync back, original page works, and reboot retains operation. Preview requires landscape and non-Glass theme. No further simulator infrastructure planned until a concrete need. Next: actual portrait room dashboard design and implementation; defer automated OTA and room profiles.
