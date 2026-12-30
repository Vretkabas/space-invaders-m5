#ifndef BULLETS_H
#define BULLETS_H
#include "design.h"
#include "global.h"

typedef struct Bullets {
    bool active; // false ==> plaats in de array is vrij
    int x;
    int y;
    int speed;
    bool player;
    Design design;
} Bullets;

void spawnBullet(Bullets bullets[MAX_BULLETS], int index, int shooterX, int shooterY, Design shooter, bool player);

int calculateBulletStartX(int x, int shooterWidth, int bulletWidth); // helper functie om midden van een design te berekenen. van daar start de bullets

int findFreeBullet(Bullets bullets[MAX_BULLETS]); // geeft index van een vrije plaats, -1 als alles vol zit.

void moveBullets(Bullets bullets[MAX_BULLETS]);

#endif
