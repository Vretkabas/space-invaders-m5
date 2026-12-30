#ifndef ENEMY_H
#define ENEMY_H
#include "design.h"
#include "global.h"
#include "player.h"

//-------------------------
// #1 Gegevens Enemy
//-------------------------

typedef struct EnemyType {
    int speed;
    int start_health;
    int score_value; // score die oplevert wanneer dood.
    Design design; // width, height, color
} EnemyType;

// enum ==> makkelijker bijhouden soort enemy
typedef enum EnemyKind {
    ENEMY_FAST,
    ENEMY_NORMAL,
    ENEMY_TANK,
    ENEMY_BOSS
} EnemyKind;

extern const EnemyType enemy_types[]; // array van enemy_types, gedefinieerd in src/enemy.cpp

// bullets hier niet bij anders heeft elke enemy er maar 1.
typedef struct Enemy {
    int x;
    int y;
    int health; // huidige
    int enemyType; // index van het enemy_type in de array van enemy_types.
} Enemy;

void initEnemy(Enemy enemies[MAX_ENEMIES], int index, int x, int y, EnemyKind enemyKind);

//-------------------------
// #2 spawn functies enemys
//-------------------------
// random functie neemt 2 MAX/MIN waarden en returnt een random waarde tussen die 2 waarden.
int random(int min, int max);

bool isFree(Enemy enemies[MAX_ENEMIES], int x, int y, int width, int height); // check of er al een enemy op die positie is. (x,y,width,height) van de nieuwe enemy.

bool spawnEnemy(Enemy enemies[MAX_ENEMIES], int index);

int findFreeEnemy(Enemy enemies[MAX_ENEMIES]); // geeft index van een vrije plaats ==> -1 als alles volzet is.

bool allEnemiesDead(Enemy enemies[MAX_ENEMIES]); // true als er geen enkele enemy meer leeft ==> spawn boss

//-------------------------
//#3 bewegen enemies
//-------------------------
void moveEnemy(Enemy enemies[MAX_ENEMIES], Player *player); // voor - 1 leven speler.

#endif