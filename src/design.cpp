#include "design.h"
#include <M5Unified.h>

void drawShape(int x, int y, Design design) {
    M5.Lcd.fillRect(x, y, design.width, design.height, design.color); // x, y, width, height, color
}

void eraseShape(int x, int y, Design design) {
    M5.Lcd.fillRect(x, y, design.width, design.height, WHITE); // x, y, width, height, color
}