#ifndef SETUP_H
#define SETUP_H
#include "esp_random.h" //https://docs.espressif.com/projects/esp-idf/en/v5.5.5/esp32/api-reference/system/random.html#_CPPv410esp_randomv
// Display height: 240, Display width: 135
#define SCREEN_WIDTH 135
#define SCREEN_HEIGHT 240

//states dat de game kan hebben. Game is eigenlijk 1 switch (main.cpp)
typedef enum { STATE_PLAYING, STATE_MENU, STATE_GAME_OVER } GameState;

//player
#define PLAYER_SPEED 10
#define PLAYER_SPAWN_X 60
#define PLAYER_SPAWN_Y 200

//enemy
#define ENEMY_SPAWN_MIN_Y 5
#define ENEMY_SPAWN_MAX_Y 80
#define MAX_ENEMIES 10 // maximum aantal vijanden op het scherm

//bullet
#define MAX_BULLETS 30
#define BULLET_SPEED 7
#define BULLET_SPAWN_RATE 1000
#define BULLET_MOVE_RATE 50

// voor de device zelf movement berekenen
#define TRESHOLD_DEVICE 0.2 


#endif