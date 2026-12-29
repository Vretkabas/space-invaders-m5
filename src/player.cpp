#include <M5Unified.h>
#include "player.h"
#include "movement.h"
#include "global.h" // voor PLAYER_SPEED
#include "design.h"

void initPlayer(Player* player, int score, int lives, int x, int y, Design design) {
    player->score = score;
    player->lives = lives;
    player->x = x;
    player->y = y;
    player->design = design;
}

void drawPlayer(const Player* player) {
    M5.Lcd.fillRect(player->x, player->y, player->design.width, player->design.height, player->design.color);  // x, y, width, height, color
}

void movePlayer(Player* player, float acc_x, float acc_y) {
    int old_x = player->x;
    int old_y = player->y;

    move(&player->x, -tiltToMovement(acc_x, PLAYER_SPEED), M5.Lcd.width(), player->design.width); // - want als acc_x positief is, dan willen we naar links bewegen, dus x moet kleiner worden.
    move(&player->y, tiltToMovement(acc_y, PLAYER_SPEED), M5.Lcd.height(), player->design.height); 

    if (old_x != player->x || old_y != player->y) {
        eraseShape(old_x, old_y, player->design); // oude pos weg ==> speler nieuwe pos
        drawShape(player->x, player->y, player->design); // teken de speler op de nieuwe positie
    }
}
