#include <M5Unified.h>
#include "movement.h"
#include "global.h" // voor PLAYER_SPEED EN TRESHOLD

int tiltToMovement(float acc, int speed) {
    if (acc > TRESHOLD_DEVICE) return speed;
    if (acc < -TRESHOLD_DEVICE) return -speed;
    return 0; // geen beweging
}


bool move(int* coord, int movement_amount, int max, int size) {
    int new_position = *coord + movement_amount; // we checken in de main zelf of we naar links of rechts willen bewegen, dus movement_amount kan positief of negatief zijn.

    // We hoeven dus niet te weten naar waar we bewegen is al berekent.
    // Wel checken of we buiten de rand van het scherm gaan bewegen. Als dat zo is, dan doen we niets en returnen false.
    if (new_position < 0 || new_position + size > max) {
        return false; // we bewegen niet buiten de rand van het scherm.
    }
    *coord = new_position;
    return true;
}


