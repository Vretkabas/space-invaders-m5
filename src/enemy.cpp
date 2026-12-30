#include "enemy.h"
#include "design.h"
#include "player.h"
#include <M5Unified.h>
#include "global.h"
#include "movement.h"

Design player_design = {20, 10, BLACK};

const EnemyType enemy_types[] = {
    {7, 1, 20, {10, 10, MAGENTA}}, // ENEMY_FAST
    {4, 3, 10, {20, 20, ORANGE}},  // ENEMY_NORMAL   (snelheid, health, score_value, design (width, height, color))
    {3, 5, 30, {30, 30, MAROON}},  // ENEMY_TANK
    {2, 5, 50, {35, 35, NAVY}}     // ENEMY_BOSS
}; // https://github.com/m5stack/m5-docs/blob/master/docs/en/api/lcd.md voor kleuren

int random(int min, int max)
{
    return esp_random() % (max - min + 1) + min; // random waarde tussen min en max
}

//-------------------------
// SPAWN ENEMY/ INIT
//-------------------------

// SpawnEnemy --> isfree? --> initEnemy
// een enemy initialiseren.
void initEnemy(Enemy enemies[MAX_ENEMIES], int index, int x, int y, EnemyKind enemyKind)
{
    // check of nog plaats in array

    enemies[index].x = x;
    enemies[index].y = y;
    enemies[index].enemyType = enemyKind;
    enemies[index].health = enemy_types[enemyKind].start_health;

    drawShape(x, y, enemy_types[enemyKind].design);
}

bool spawnEnemy(Enemy enemies[MAX_ENEMIES], int index)
{
    if (index < 0 || index >= MAX_ENEMIES)
        return false;

    // Beslis welke type enemy spawned.
    EnemyKind enemyKind = (EnemyKind)random(ENEMY_FAST, ENEMY_TANK);
    Design design = enemy_types[enemyKind].design;

    int i = 0;
    // we proberen 20 keer nieuwe locatie te verkrijgen dat free is.
    while (i < 20)
    {
        int x = SCREEN_WIDTH - design.width;
        int y = random(ENEMY_SPAWN_MIN_Y, ENEMY_SPAWN_MAX_Y);

        if (isFree(enemies, x, y, design.width, design.height))
        {
            initEnemy(enemies, index, x, y, enemyKind);
            return true;
        }
        i++;
    }
    return false;
}

bool isFree(Enemy enemies[MAX_ENEMIES], int x, int y, int width, int height)
{
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        if (enemies[i].health <= 0)
        {
            continue; // enemy is dood of op die index is er nog geen enemy geinit.
        }
        // Dingen die we moeten checken:
        // kijk of x of y voorkomt in de enemy[i] zijn positie. We moeten rekening houden met de design.
        // makkelijker is om te zien of de enemy niet overlappen
        // dus check 4 dingen ==> rechts? onder? boven? links? ==> nee? ==> ze overlappen..

        int height2 = enemy_types[enemies[i].enemyType].design.height;
        int width2 = enemy_types[enemies[i].enemyType].design.width;

        // check volgorde: rechts? links? onder? boven?
        if (x > enemies[i].x + width2 || x + width < enemies[i].x ||
            y > enemies[i].y + height2 || y + height < enemies[i].y)
        {
            continue; // geen overlap ==> ga naar volgende..
        }

        return false; // ze overlappen, geen plaats vrij ..
    }

    return true; // er is plaats! ==> return true
}

// health 0 ==> plaats nog nooit gebruikt, -1 ==> enemy is dood duss plaats niet opnieuw gebruiken
int findFreeEnemy(Enemy enemies[MAX_ENEMIES])
{
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        if (enemies[i].health == 0)
        {
            return i;
        }
    }
    return -1; // alle enemies zijn al gespawnd
}

bool allEnemiesDead(Enemy enemies[MAX_ENEMIES]) {
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        if (enemies[i].health > 0)
        {
            return false; // enemy leeft nog dus niet allemaal dood
        }
    }
    // geen enkele enemy gevonden dat leven is
    return true;
}


//-------------------------
// Beweeg vijanden.. ook checken of ze rand raken..
//-------------------------

// enemy bewegen enkel naar links dus enkel x
void moveEnemy(Enemy enemies[MAX_ENEMIES], Player *player)
{
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        EnemyType enemyType = enemy_types[enemies[i].enemyType];
        Design design = enemyType.design;
        int old_x = enemies[i].x;

        if (enemies[i].health <= 0)
        {
            continue; // enemy is dood of op die index is er nog geen enemy geinit.
        }
        // beweeg vijand i, als false terugkrijgt ==> vijand is aan einde dus -1 leven..
        if (move(&enemies[i].x, -enemyType.speed, SCREEN_WIDTH, design.width))
        {
            // speler heeft kunnen bewegen. eerst oude enemy erasen en dan op nieuwe pos tekenen.
            eraseShape(old_x, enemies[i].y, design);
            drawShape(enemies[i].x, enemies[i].y, design);
        }
        else
        {
            enemies[i].health = -1;
            eraseShape(old_x, enemies[i].y, design);
            // -1 leven speler ook
            loseLife(player);
        };
    }
}
