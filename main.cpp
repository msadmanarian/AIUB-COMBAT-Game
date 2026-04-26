#include <windows.h>  // remove if on Linux
#include <GL/glut.h>
#include <stdlib.h>
#include <time.h>
#include "Game.h"
#include "Utils.h"

void display() {
    renderGame();
}

void keyboard(unsigned char key, int x, int y) {
    handleGameKeyboard(key, x, y);
}

void keyboardUp(unsigned char key, int x, int y) {
    if (key == ' ') releaseBlock();
}

void special(int key, int x, int y) {
    handleGameSpecial(key, x, y, 1);
}

void specialUp(int key, int x, int y) {
    handleGameSpecial(key, x, y, 0);
}

void idle() {
    float dt = getDeltaTime();
    if (isStoryActive())
        updateStory(dt);
    else
        updateGame(dt);
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WIN_WIDTH, WIN_HEIGHT);
    glutCreateWindow("AIUB COMBAT");
    glClearColor(0,0,0,1);
    srand((unsigned)time(NULL));
    loadHighscore();
    showStory();

    glutDisplayFunc(display);
    glutIdleFunc(idle);
    glutKeyboardFunc(keyboard);
    glutKeyboardUpFunc(keyboardUp);
    glutSpecialFunc(special);
    glutSpecialUpFunc(specialUp);

    glutMainLoop();
    return 0;
}