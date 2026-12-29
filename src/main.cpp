#include <M5Unified.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "EEPROM.h"
#include "player.h"
#include "global.h"
#include "movement.h"
#include "enemy.h"

Player player;
Enemy enemies[MAX_ENEMIES]; // globale variabelen starten altijd op 0.
GameState state = STATE_PLAYING;
unsigned long mainLoopTimer = 0;
unsigned long spawnEnemysTimer = 0;
unsigned long moveEnemysTimer = 0;
unsigned int indexSpanwEnemy = 1; // we laten er een samen spawnen met speler in setup()

void showGameOver()
{
  M5.Lcd.fillScreen(WHITE);
  M5.Lcd.setTextColor(BLACK); // anders wit op wit
  M5.Lcd.setTextSize(2);
  M5.Lcd.setCursor(10, 80);
  M5.Lcd.print("GAME OVER");
  M5.Lcd.setCursor(10, 110);
  M5.Lcd.printf("Score: %d", player.score);
}

void resetGame() {
  M5.Lcd.fillScreen(WHITE);

  for (int i = 0; i < MAX_ENEMIES; i++)
  {
    enemies[i].health = 0;
  }

  Design player_design = {10, 10, BLACK};
  spawnPlayer(&player, 0, 3, PLAYER_SPAWN_X, PLAYER_SPAWN_Y, player_design);
  spawnEnemy(enemies, 0);
  indexSpanwEnemy = 1;

  mainLoopTimer = millis();
  spawnEnemysTimer = millis();
  moveEnemysTimer = millis();

  state = STATE_PLAYING;
}

void setup()
{
  // Initialize the M5StickC object
  M5.begin();
  M5.Imu.init();
  Serial.begin(115200);
  Serial.flush();
  EEPROM.begin(512);
  resetGame(); //start game
}

void loop()
{
  M5.update();
  switch (state)
  {
  case STATE_PLAYING:
    if (millis() - mainLoopTimer >= 500)
    {

      mainLoopTimer = millis();
      float acc_x = 0, acc_y = 0, acc_z = 0;
      M5.Imu.getAccelData(&acc_x, &acc_y, &acc_z);

      movePlayer(&player, acc_x, acc_y); // beweeg de speler op basis van accelerometer data
    }

    // enemy handling
    // spawn
    if (millis() - spawnEnemysTimer >= 5000) // 5sec
    {
      spawnEnemy(enemies, indexSpanwEnemy);
      indexSpanwEnemy++;
      spawnEnemysTimer = millis();
    }
    // beweeg
    if (millis() - moveEnemysTimer >= 1000) // elke seconde
    {
      moveEnemy(enemies, &player);
      moveEnemysTimer = millis();
    }

    if (player.lives <= 0) {
      showGameOver();
      state = STATE_GAME_OVER;
    }
    break;


  case STATE_MENU:
    break;


  case STATE_GAME_OVER:
    if (M5.BtnA.wasPressed()) {
      resetGame();
    }
    break;
  }
}