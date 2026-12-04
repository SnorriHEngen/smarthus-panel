# Architecture

Smarthus Panel extends TouchDeck with room-specific native LVGL UI. The public firmware fork owns generic components and configuration contracts; private household configuration belongs outside this repository. HA remains the source of truth for entity state.

Target: JC3248W535, ESP32-S3, 16 MiB flash, 8 MiB PSRAM, 320x480 (480x320 landscape). Build: PlatformIO jc3248w535, Arduino/ESP-IDF, LVGL 9.5.

Existing boundaries:
- src/deck_ha.h/.cpp: HA WebSocket task, entity store and queued service calls.
- src/deck_ui*.cpp: LVGL rendering, tile binding, navigation and details.
- src/deck_config.cpp: JSON parsing and LittleFS persistence.
- src/deck_panel*, deck_touch*: hardware.
- src/web_server.cpp, portal_auth.cpp: portal, configuration and OTA.
- NVS stores HA credentials separately from deck JSON.

Keep these boundaries; new UI should consume a small testable state/action adapter over existing HA APIs. A desktop LVGL simulator with fake state/actions is a proposed next phase, not an implemented feature. Prefer shared native UI code rather than a separate HTML imitation.

Two OTA app slots (0x640000 bytes each); partition changes require USB flashing. Automatic rollback, transport security and recovery behavior need verification before fleet rollout. PIN over HTTP is not encryption. No public exposure of device portals.
