#ifndef ENEMY_H
#define ENEMY_H
#include "design.h"
#include "bullets.h"

typedef struct EnemyType {
    int speed;
    int health;
    int score_value; // score die oplevert wanneer dood.
    Design design; // width, height, color
} EnemyType;

// enum ==> makkelijker bijhouden soort enemy
enum EnemyKind {
    ENEMY_NORMAL,
    ENEMY_FAST,
    ENEMY_TANK,
    ENEMY_BOSS
};

const EnemyType enemy_types[]; // array van enemy_types, gedefinieerd in src/enemy.cpp

// bullets hier niet bij anders heeft elke enemy er maar 1.
typedef struct Enemy {
    int x;
    int y;
    int enemyType; // index van het enemy_type in de array van enemy_types.
} Enemy;

#endif