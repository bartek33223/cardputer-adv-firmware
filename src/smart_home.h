#pragma once

// Smart Home dashboard. Device control is intentionally routed through a future
// Raspberry Pi bridge; the Cardputer does not pretend cloud devices are local.
void smartHomeEnter();
void drawSmartHome();
void smartHomeKey(char key);
