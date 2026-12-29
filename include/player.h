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

void initPlayer(Player* player, int score, int lives, int x, int y, Design design); // functie om speler te initialiseren (pointer)

void drawPlayer(const Player* player); // functie om speler op het scherm te tekenen (const leest enkel) (pointer)

void movePlayer(Player* player, float acc_x, float acc_y); // functie om speler te bewegen (pointer)


#endif