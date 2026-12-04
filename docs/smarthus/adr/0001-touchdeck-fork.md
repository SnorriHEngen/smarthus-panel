# ADR 0001: Extend TouchDeck rather than rewrite

Status: Accepted for initial development.

Use the MIT-licensed TouchDeck fork for native ESP32-S3 firmware. Preserve upstream HA client, drivers and configuration support while developing reusable LVGL UI. Keep household configuration separate from the public fork. Use PR-based upstream synchronization and a single-board baseline before changing behavior.

Alternatives: ESPHome/LVGL from scratch, browser-based dashboards. The former duplicates working integration; the latter cannot directly run on this device as a normal browser. Tradeoffs: C++/LVGL instead of JavaScript, upstream merge maintenance, simulator adaptation and embedded resource limits.

OTA rollback and simulator feasibility are not yet established.
