#include <M5Unified.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "EEPROM.h"
#include "player.h"
#include "global.h"
#include "movement.h"

Player player;
unsigned long vorigePrint = 0;

void setup()
{
  // Initialize the M5StickC object
  M5.begin();
  M5.Imu.init();
  Serial.begin(115200);
  Serial.flush();
  EEPROM.begin(512);

  // Lcd display
  M5.Lcd.fillScreen(WHITE); // witte bg en vijanden+speler kleur bepaalt bij initialisatie.

  // initialise the player
  Design player_design = {20, 10, BLACK}; // width, height, color
  // Display height: 240, Display width: 135 gekregen dankzij M5.Lcd.height() en width
  initPlayer(&player, 0, 3, 60, 200, player_design); // score, lives, x, y, design
  drawPlayer(&player);
}

void loop()
{
  M5.update();
  M5.Lcd.setCursor(0, 0);

  if (millis() - vorigePrint >= 500)
  {
    vorigePrint = millis();
    float acc_x = 0, acc_y = 0, acc_z = 0;
    M5.Imu.getAccelData(&acc_x, &acc_y, &acc_z);

    movePlayer(&player, acc_x, acc_y); // beweeg de speler op basis van accelerometer data
  }
}