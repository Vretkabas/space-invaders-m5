#include "bullets.h"
#include "global.h"
#include "movement.h"
#include <M5Unified.h>

const Design bulletDesign = {5, 5, RED};

void spawnBullet(Bullets bullets[MAX_BULLETS], int index, int shooterX, int shooterY, Design shooter, bool player)
{
    int x = calculateBulletStartX(shooterX, shooter.width, bulletDesign.width);
    int y = player ? shooterY - bulletDesign.height // speler ==> boven hem
                   : shooterY + shooter.height;     // enemy ==> onder hem

    bullets[index].active = true;
    bullets[index].x = x;
    bullets[index].y = y;
    bullets[index].speed = player ? -BULLET_SPEED : BULLET_SPEED; // omhoog of omlaag
    bullets[index].player = player;
    bullets[index].design = bulletDesign;

    drawShape(x, y, bulletDesign);
}

int calculateBulletStartX(int x, int shooterWidth, int bulletWidth)
{
    return x + (shooterWidth - bulletWidth) / 2;
}

int findFreeBullet(Bullets bullets[MAX_BULLETS])
{
    for (int i = 0; i < MAX_BULLETS; i++)
    {
        if (!bullets[i].active)
        {
            return i;
        }
    }
    return -1; // alle bullets zijn in gebruik..
}

void moveBullets(Bullets bullets[MAX_BULLETS])
{
    for (int i = 0; i < MAX_BULLETS; i++)
    {
        if (!bullets[i].active)
        {
            continue; // geen bullet op deze plaats
        }

        Design design = bullets[i].design;
        int old_x = bullets[i].x;
        int old_y = bullets[i].y;

        if (move(&bullets[i].y, bullets[i].speed, SCREEN_HEIGHT, design.height)) {
            eraseShape(old_x, old_y, design);
            drawShape(bullets[i].x, bullets[i].y, design);
        }
        else
        {
            // uit scherm ==> plaats komt terug vrij
            eraseShape(old_x, old_y, design);
            bullets[i].active = false;
        }
    }
}