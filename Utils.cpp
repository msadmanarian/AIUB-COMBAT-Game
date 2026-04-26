#include "Utils.h"
#include <stdio.h>

void drawRect(float x, float y, float w, float h, float r, float g, float b) {
    glColor3f(r, g, b);
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + w, y);
    glVertex2f(x + w, y + h);
    glVertex2f(x, y + h);
    glEnd();
}

void drawText(float x, float y, void* font, const char* str) {
    glRasterPos2f(x, y);
    for (const char* c = str; *c; c++)
        glutBitmapCharacter(font, *c);
}

void drawHealthBar(float x, float y, float w, float h, float cur, float max, float r, float g, float b) {
    float percent = cur / max;
    if (percent < 0) percent = 0;
    drawRect(x, y, w, h, 0.3f, 0.3f, 0.3f);
    drawRect(x, y, w * percent, h, r, g, b);
}

float getDeltaTime() {
    static float last = 0;
    float now = (float)glutGet(GLUT_ELAPSED_TIME) / 1000.0f;
    float dt = now - last;
    if (dt > 0.033f) dt = 0.033f;
    last = now;
    return dt;
}