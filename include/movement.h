#ifndef MOVEMENT_H
#define MOVEMENT_H
// file voor beweging van alles (speler, vijanden, kogels)

// Als bool true geeft ==> niet tegen de rand + nieuwe positie is verandert geweest.
bool move(int* coord, int movement_amount, int max, int size); // max ==> maximum waarde van de coordinaat (x of y) en size ==> grootte van het object (speler, vijand, kogel)
int tiltToMovement(float acc, int speed);

#endif