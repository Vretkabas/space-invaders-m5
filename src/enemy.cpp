#include "enemy.h"
#include "design.h"
#include <M5Unified.h> // voor kleuren

#define MAX_ENEMIES 10 // maximum aantal vijanden op het scherm

Design player_design = {20, 10, BLACK};

const EnemyType enemy_types[MAX_ENEMIES] = {
    {4, 3, 10, {10, 10, ORANGE}},   // ENEMY_NORMAL   (snelheid, health, score_value, design (width, height, color))
    {7, 1, 20, {10, 10, MAGENTA}}, // ENEMY_FAST
    {3, 5, 30, {15, 15, MAROON}},  // ENEMY_TANK
    {2, 5, 50, {20, 20, NAVY}} // ENEMY_BOSS
}; // https://github.com/m5stack/m5-docs/blob/master/docs/en/api/lcd.md voor kleuren


// een enemy initialiseren
void initEnemy(Enemy* enemy, int x, int y, EnemyKind enemyKind) {
    enemy->x = x;
    enemy->y = y;
    enemy->enemyType = enemyKind;
}

