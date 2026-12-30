#ifndef HIT_H
#define HIT_H
#include "global.h"
#include "enemy.h"
#include "bullets.h"

// Deze "file" checken we alles concering hits/collision van dingen

// check of twee objecten overlappen..
bool overlaps(int x1, int y1, Design d1, int x2, int y2, Design d2);
void checkEnemyHit(Enemy enemies[MAX_ENEMIES], Player* player); // player nodig om te zien of hij vijand raakt.
void checkBulletHit(Bullets bullets[MAX_BULLETS], Enemy enemies[MAX_ENEMIES], Player *player);

#endif