#ifndef DESIGN_H
#define DESIGN_H
#include <stdint.h>

typedef struct Design {
    int width;
    int height;
    uint16_t color;
} Design;

void drawShape(int x, int y, Design design); // functie om een shape te tekenen op het scherm. zo maar 1 keer de functie.
void eraseShape(int x, int y, Design design); // functie om een shape te wissen op het scherm. zo maar 1 keer de functie.

#endif