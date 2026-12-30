#include "hit.h"

bool overlaps(int x1, int y1, Design d1, int x2, int y2, Design d2)
{                                                   // zelfde logica als in enemy.cpp
    if (x1 > x2 + d2.width || x1 + d1.width < x2 || // 1 ligt rechts van 2 ,1 ligt links van 2
        y1 > y2 + d2.height ||                      // 1 ligt onder 2
        y1 + d1.height < y2)                        // 1 ligt boven 2
    {
        return false;
    }
    return true;
}

// Hier kijken we of een player een enemy raakt. Kan enemy verdwijnt ook maar speler verliest een leven
// kan dus gebruikt worden als laatste hoop..
void checkEnemyHit(Enemy enemies[MAX_ENEMIES], Player *player)
{
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        if (enemies[i].health <= 0)
        {
            continue; // geen enemy op deze i
        }

        Design design = enemy_types[enemies[i].enemyType].design;

        // enemy raakt speler ==> enemy weg, -1 leven
        if (overlaps(enemies[i].x, enemies[i].y, design, player->x, player->y, player->design))
        {
            enemies[i].health = -1;
            eraseShape(enemies[i].x, enemies[i].y, design);
            drawShape(player->x, player->y, player->design); // erase doet ook stuk van speler weg
            loseLife(player);
            continue; // enemy is weg ==> next
        }

        // Speler raakt enemy niet. Een enemy dat een enemy raakt. TANK kan bv nooit FAST inhalen.
        // Dus we verijderen altijd laagste in de enum. Bv FAST (0) raakt normal (1) ==> FAST 'explodeerd' zogezegd..
        for (int j = i + 1; j < MAX_ENEMIES; j++) // i + 1 want als je met zichzelf vergelijkt ==> overlapt zwz..
        {
            if (enemies[j].health <= 0)
            {
                continue; // geen enemy op deze j
            }

            Design design2 = enemy_types[enemies[j].enemyType].design;
            if (!overlaps(enemies[i].x, enemies[i].y, design, enemies[j].x, enemies[j].y, design2))
            {
                // raken mekaar niet ==> volgende j
                continue;
            }

            // ze raken mekaar!! collision. verwijder laagste enumType..
            if (enemies[i].enemyType <= enemies[j].enemyType)
            {
                enemies[i].health = -1;
                eraseShape(enemies[i].x, enemies[i].y, design);
                drawShape(enemies[j].x, enemies[j].y, design2); // j blijft over
                break;                                          // i is weg ==> stop met vergelijken
            }
            else
            {
                enemies[j].health = -1;
                eraseShape(enemies[j].x, enemies[j].y, design2);
                drawShape(enemies[i].x, enemies[i].y, design); // i blijft over
            }
        }
    }
}

// nu nog juist checken of een bullet iets hit.
void checkBulletHit(Bullets bullets[MAX_BULLETS], Enemy enemies[MAX_ENEMIES], Player *player)
{
    // Bullets van enemies kunnen door andere enemies vliegen. Anders gebeuren er teveel doden tussen enemies. collision is al genoeg..
    for (int i = 0; i < MAX_BULLETS; i++)
    {
        if (!bullets[i].active)
        {
            continue; // geen bullet op deze i, anders zouden oude bullets ook hitten
        }
        // we kunnen gewoon zelfde overlaps functie gebruiken weer..
        // eerst kijken of bullet van enemy of player is..
        if (bullets[i].player)
        {
            // is van speler ==> check of we enemies raken.
            for (int j = 0; j < MAX_ENEMIES; j++)
            {
                // check of er enemy is hier.
                if (enemies[j].health <= 0)
                {
                    continue;
                }
                Design design2 = enemy_types[enemies[j].enemyType].design;
                if (!overlaps(bullets[i].x, bullets[i].y, bullets[i].design, enemies[j].x, enemies[j].y, design2))
                {
                    // ze overlapt niet j ==> check volgende enemy
                    continue;
                }

                // ze raken wel ==> we laten kogel verdwijnen - 1 leven + checken is vijand dood? ==> verdwijn
                // als vijand niet dood ==> herteken
                enemies[j].health--;

                // bullet innactief zetten + verdwijn
                bullets[i].active = false;
                eraseShape(bullets[i].x, bullets[i].y, bullets[i].design);

                // check dood?
                if (enemies[j].health <= 0)
                {
                    // we zetten health ook op -1 !!! belangerijk
                    // stel er kon een enemy niet spawnen op een bepaald moment ==> die index wordt geskipped.
                    // er is een functie die alles afgaat om te checken welke de eerstvolgende plaats vrij is in de array
                    // maar die checkt voor 0 dus dan zouden er oneindig veel enemys spawnen..
                    enemies[j].health = -1;
                    eraseShape(enemies[j].x, enemies[j].y, design2);
                    // score speler niet vergeten :)
                    player->score += enemy_types[enemies[j].enemyType].score_value;
                }
                else
                {
                    drawShape(enemies[j].x, enemies[j].y, design2); // leeft nog ==> herteken
                }
                break; // bullet is weg ==> geen andere enemies meer checken
            }
        }

        else // bullet is van enemy
        {
            if (overlaps(player->x, player->y, player->design, bullets[i].x, bullets[i].y, bullets[i].design))
            {
                // kogel heeft speler geraakt.
                // kan zijn dat speler door 2 bullets tegelijk wordt gehit ==> check altijd <= ..
                loseLife(player);
                bullets[i].active = false;
                eraseShape(bullets[i].x, bullets[i].y, bullets[i].design);
                drawShape(player->x, player->y, player->design); // erase doet ook stuk van speler weg
            }
        }
    }
}
