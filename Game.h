#ifndef GAME_H
#define GAME_H
#include "Constants.h"
#include "Fighter.h"

void updateGame(float dt);
void renderGame();
void handleGameKeyboard(unsigned char key, int x, int y);
void handleGameSpecial(int key, int x, int y, int down);
void resetGame();
void loadHighscore();
void saveHighscore(int score);
int getHighscore();
void showStory();
int isStoryActive();
void updateStory(float dt);
void releaseBlock();   // to release block on key up

#endif