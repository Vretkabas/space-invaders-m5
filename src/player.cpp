#include <M5Unified.h>
#include "player.h"
#include "movement.h"
#include "global.h" // voor PLAYER_SPEED
#include "design.h"

void spawnPlayer(Player* player, int score, int lives, int x, int y, Design design) {
    player->score = score;
    player->lives = lives;
    player->x = x;
    player->y = y;
    player->design = design;
    drawShape(player->x, player->y, player->design); // teken de speler op het scherm bij initialisatie
}

void movePlayer(Player* player, float acc_x, float acc_y) {
    int old_x = player->x;
    int old_y = player->y;

    move(&player->x, -tiltToMovement(acc_x, PLAYER_SPEED), SCREEN_WIDTH, player->design.width); // - want als acc_x positief is, dan willen we naar links bewegen, dus x moet kleiner worden.
    move(&player->y, tiltToMovement(acc_y, PLAYER_SPEED), SCREEN_HEIGHT, player->design.height); 

    if (old_x != player->x || old_y != player->y) {
        eraseShape(old_x, old_y, player->design); // oude pos weg ==> speler nieuwe pos
        drawShape(player->x, player->y, player->design); // teken de speler op de nieuwe positie
    }
}

void loseLife(Player *player) 
{
    player->lives = player->lives - 1;
}