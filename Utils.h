#ifndef UTILS_H
#define UTILS_H
#include <GL/glut.h>

void drawRect(float x, float y, float w, float h, float r, float g, float b);
void drawText(float x, float y, void* font, const char* str);
void drawHealthBar(float x, float y, float w, float h, float cur, float max, float r, float g, float b);
float getDeltaTime();

#endif