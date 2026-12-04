# Smarthus Panel agent instructions

Read docs/smarthus/architecture.md, roadmap.md and development.md before changes. Preserve upstream MIT license and attribution. This is a public fork: never commit household entity IDs, IPs, tokens, WiFi credentials, real exports, flash dumps or screenshots containing private data. Use synthetic fixtures.

Target Guition JC3248W535 ESP32-S3 N16R8, LVGL 9.5, PlatformIO env jc3248w535. Keep HA transport, display and touch drivers unchanged unless a task explicitly requires changes. Prefer isolated reusable UI components; respect LVGL loop-task ownership and HA task boundaries. Do not introduce blocking network work into rendering. Preserve existing behavior and config compatibility; document migrations.

Work on a branch, inspect existing code first, keep diffs focused. Run pio run -e jc3248w535 (never parallel builds in same checkout), report actual results and untested hardware behavior. Use mock data for UI iteration; simulator is planned, not available yet. No flashing, OTA, live HA calls, factory reset, releases or upstream merges without explicit approval. Never expose secrets in logs. Open PRs against this fork, not upstream. Do not auto-merge. Update docs and ADRs for architectural changes.
