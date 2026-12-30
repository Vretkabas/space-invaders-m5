#include <M5Unified.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "EEPROM.h"
#include "player.h"
#include "global.h"
#include "movement.h"
#include "enemy.h"
#include "bullets.h"
#include "hit.h"

Player player;
Enemy enemies[MAX_ENEMIES]; // globale variabelen starten altijd op 0.
Bullets bullets[MAX_BULLETS];
GameState state = STATE_PLAYING;
unsigned long mainLoopTimer = 0;
unsigned long spawnEnemysTimer = 0;
unsigned long moveEnemysTimer = 0;
unsigned long spawnBulletsTimer = 0;
unsigned long moveBulletsTimer = 0;

bool bossSpawned = false;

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

void resetGame()
{
  M5.Lcd.fillScreen(WHITE);

  bossSpawned = false;

  for (int i = 0; i < MAX_ENEMIES; i++)
  {
    enemies[i].health = 0;
  }

  for (int i = 0; i < MAX_BULLETS; i++)
  {
    bullets[i].active = false;
  }

  Design player_design = {10, 10, BLACK};
  spawnPlayer(&player, 0, 3, PLAYER_SPAWN_X, PLAYER_SPAWN_Y, player_design);
  spawnEnemy(enemies, 0);

  mainLoopTimer = millis();
  spawnEnemysTimer = millis();
  moveEnemysTimer = millis();
  spawnBulletsTimer = millis();
  moveBulletsTimer = millis();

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
  resetGame(); // start game
}

void loop()
{
  M5.update();
  switch (state)
  {
  case STATE_PLAYING:
    //-----------------------
    // player handling
    //-----------------------
    if (M5.BtnA.wasPressed())
    {
      int index = findFreeBullet(bullets);
      // er is plaats! speler kan schieten..
      if (index != -1)
      {
        spawnBullet(bullets, index, player.x, player.y, player.design, true);
      }
    }
    if (millis() - mainLoopTimer >= 500)
    {

      mainLoopTimer = millis();
      float acc_x = 0, acc_y = 0, acc_z = 0;
      M5.Imu.getAccelData(&acc_x, &acc_y, &acc_z);

      movePlayer(&player, acc_x, acc_y); // beweeg de speler op basis van accelerometer data
    }

    //-----------------------
    // enemy handling
    //-----------------------
    // spawn
    if (millis() - spawnEnemysTimer >= 5000) // 5sec
    {
      int index = findFreeEnemy(enemies);
      if (index != -1)
      {
        spawnEnemy(enemies, index);
      }
      else if (!bossSpawned && allEnemiesDead(enemies)) // alles gespawnd en dood ==> boss
      {
        Design bossDesign = enemy_types[ENEMY_BOSS].design;
        initEnemy(enemies, 0, SCREEN_WIDTH - bossDesign.width, ENEMY_SPAWN_MIN_Y, ENEMY_BOSS);
        bossSpawned = true;
      }
      // boss is dood spawn trug opnieuw alle enemies
      else if (bossSpawned && allEnemiesDead(enemies))
      {
        for (int i = 0; i < MAX_ENEMIES; i++)
        {
          enemies[i].health = 0; // alle plaatsen terug vrij
        }
        bossSpawned = false;
        spawnEnemy(enemies, 0); // eerste enemy van de nieuwe ronde
      }
      spawnEnemysTimer = millis();
    }
    // beweeg
    if (millis() - moveEnemysTimer >= 1000) // elke seconde
    {
      moveEnemy(enemies, &player);
      moveEnemysTimer = millis();
    }

    //-----------------------
    // bullet handling
    //-----------------------
    // beweeg
    if (millis() - moveBulletsTimer >= BULLET_MOVE_RATE)
    {
      moveBullets(bullets);
      moveBulletsTimer = millis();
    }
    // elke levende enemy schiet
    if (millis() - spawnBulletsTimer >= BULLET_SPAWN_RATE)
    {
      for (int i = 0; i < MAX_ENEMIES; i++)
      {
        if (enemies[i].health <= 0)
        {
          continue; // geen enemy op deze plaats
        }

        int index = findFreeBullet(bullets);
        if (index == -1)
        {
          break; // geen plaats meer voor een nieuwe bullet
        }

        Design enemyDesign = enemy_types[enemies[i].enemyType].design;
        spawnBullet(bullets, index, enemies[i].x, enemies[i].y, enemyDesign, false);
      }
      spawnBulletsTimer = millis();
    }

    // 2 checks van de hits zowel bullets als collisions
    checkEnemyHit(enemies, &player);
    checkBulletHit(bullets, enemies, &player);

    if (player.lives <= 0)
    {
      showGameOver();
      state = STATE_GAME_OVER;
    }
    break;

  case STATE_MENU:
    break;

  case STATE_GAME_OVER:
    if (M5.BtnA.wasPressed())
    {
      resetGame();
    }
    break;
  }
}