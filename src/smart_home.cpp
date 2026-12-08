#include "smart_home.h"
#include "globals.h"
#include <WiFi.h>

namespace {
  int selectedItem = 0;
  bool detailPage = false;
  const char* ITEMS[] = {"Tuya Light", "Imou Camera", "MOVA Robot", "LG TV", "Scenes"};
  const char* DETAILS[] = {
    "Tuya / Smart Life bulb",
    "Imou Life camera",
    "MOVA / Dreame robot",
    "LG webOS television",
    "Home automation scenes"
  };
  const int ITEM_COUNT = sizeof(ITEMS) / sizeof(ITEMS[0]);

  void drawHeader() {
    cv.fillRect(0, 0, SW, 19, 0x0841);
    cv.setTextDatum(middle_left);
    cv.setTextColor(ACCENT, 0x0841);
    cv.setTextSize(1);
    cv.drawString("SMART HOME", 6, 9);
    cv.setTextDatum(middle_right);
    uint16_t statusColor = WiFi.status() == WL_CONNECTED ? TFT_GREEN : TFT_ORANGE;
    const char* statusText = WiFi.status() == WL_CONNECTED ? "WIFI ON" : "WIFI OFF";
    cv.setTextColor(statusColor, 0x0841);
    cv.drawString(statusText, SW - 6, 9);
  }

  void drawFooter(const char* hint) {
    cv.drawFastHLine(0, SH - 13, SW, DIM_BORDER);
    cv.setTextDatum(bottom_center);
    cv.setTextColor(ICON_DIM, TFT_BLACK);
    cv.setTextSize(1);
    cv.drawString(hint, SW / 2, SH - 1);
  }
}

void smartHomeEnter() {
  selectedItem = 0;
  detailPage = false;
  dirty = true;
}

void drawSmartHome() {
  cv.fillScreen(TFT_BLACK);
  drawHeader();
  if (detailPage) {
    cv.setTextDatum(top_left);
    cv.setTextColor(TFT_WHITE, TFT_BLACK);
    cv.setTextSize(1);
    cv.drawString(ITEMS[selectedItem], 8, 29);
    cv.setTextColor(ACCENT, TFT_BLACK);
    cv.drawString(DETAILS[selectedItem], 8, 46);
    cv.drawRoundRect(7, 63, SW - 14, 34, 5, DIM_BORDER);
    cv.setTextColor(TFT_ORANGE, TFT_BLACK);
    cv.drawString("BRIDGE NOT CONNECTED", 14, 74);
    cv.setTextColor(ICON_DIM, TFT_BLACK);
    cv.drawString("Raspberry Pi setup needed", 14, 87);
    cv.drawString("No device command was sent.", 8, 108);
    drawFooter("ENTER: back   `: main menu");
    return;
  }
  cv.setTextDatum(top_left);
  cv.setTextColor(ICON_DIM, TFT_BLACK);
  cv.setTextSize(1);
  cv.drawString("HOME BRIDGE", 8, 23);
  cv.setTextDatum(top_right);
  cv.setTextColor(TFT_ORANGE, TFT_BLACK);
  cv.drawString("OFFLINE", SW - 8, 23);
  for (int i = 0; i < ITEM_COUNT; ++i) {
    const int y = 35 + i * 17;
    const bool active = (i == selectedItem);
    const uint16_t bg = active ? CARD_BG : TFT_BLACK;
    const uint16_t fg = active ? ACCENT : TFT_WHITE;
    if (active) cv.fillRoundRect(5, y - 1, SW - 10, 16, 3, bg);
    else cv.drawFastHLine(8, y + 15, SW - 16, DIM_BORDER);
    cv.setTextDatum(middle_left);
    cv.setTextColor(fg, bg);
    cv.drawString(ITEMS[i], 11, y + 7);
    cv.setTextDatum(middle_right);
    cv.setTextColor(TFT_ORANGE, bg);
    cv.drawString(i == 4 ? "WAIT" : "OFFLINE", SW - 11, y + 7);
  }
  drawFooter("arrows: select   ENTER: details   `: exit");
}

void smartHomeKey(char key) {
  if (key == 96) { screen = SCREEN_MENU; dirty = true; return; }
  if (detailPage) {
    if (key == '\n' || key == ' ' || key == ';' || key == ',' || key == '.' || key == '/') {
      detailPage = false;
      dirty = true;
    }
    return;
  }
  if (key == ';' || key == ',') {
    selectedItem = (selectedItem + ITEM_COUNT - 1) % ITEM_COUNT;
    dirty = true;
  } else if (key == '.' || key == '/') {
    selectedItem = (selectedItem + 1) % ITEM_COUNT;
    dirty = true;
  } else if (key == '\n') {
    detailPage = true;
    dirty = true;
  }
}
