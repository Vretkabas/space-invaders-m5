#ifndef PLAYER_H
#define PLAYER_H
#include "design.h"

typedef struct Player {
    int score;
    int lives;
    int x;
    int y;
    Design design;
} Player;

void spawnPlayer(Player* player, int score, int lives, int x, int y, Design design); // functie om speler te initialiseren (pointer)

void movePlayer(Player* player, float acc_x, float acc_y); // functie om speler te bewegen (pointer)

void loseLife(Player *player); // simpele functie dat -1 health doet.. als ja returned ==> dood stop spel dan.

#endif