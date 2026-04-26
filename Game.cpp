#include "Game.h"
#include "Utils.h"
#include "Fighter.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>      // for fabs()

static GameState currentState = STATE_STORY;
static Fighter player, enemy;
static float gameTime = 0.0f;
static int eclipseMode = 0;
static int leftPressed = 0, rightPressed = 0;
static int highscore = 0;

// Story variables
static float storyTimer = 0.0f;
static int storyLineIndex = 0;
static const char* storyLines[] = {
    "🌑 THE PROLOGUE: FALL OF THE MASTER",
    "Once, I was a great, invincible warrior.",
    "I discovered the Gates of the Void...",
    "Driven by arrogance, I broke the seals.",
    "A wave of dark energy erupted!",
    "Demons tore away my flesh, drained my soul.",
    "I became a living shadow... a faceless silhouette.",
    "Now I must hunt down the demons I freed.",
    "🔥 Act I: The Burning Dojo",
    "🌊 Act II: The Sunken City",
    "🏔️ Act III: The Frozen Peak",
    "And face the intergalactic conqueror!",
    "Press ENTER to begin your fight..."
};
static int totalStoryLines = sizeof(storyLines)/sizeof(storyLines[0]);

void loadHighscore() {
    FILE* f = fopen("highscores.dat", "rb");
    if (f) {
        fread(&highscore, sizeof(int), 1, f);
        fclose(f);
    } else {
        highscore = 0;
    }
}

void saveHighscore(int score) {
    if (score > highscore) {
        highscore = score;
        FILE* f = fopen("highscores.dat", "wb");
        if (f) {
            fwrite(&highscore, sizeof(int), 1, f);
            fclose(f);
        }
    }
}

int getHighscore() { return highscore; }

void resetGame() {
    initFighter(&player, 200);
    initFighter(&enemy, 600);
    eclipseMode = 0;
    gameTime = 0;
    leftPressed = rightPressed = 0;
    currentState = STATE_FIGHT;
}

void showStory() {
    currentState = STATE_STORY;
    storyTimer = 0.0f;
    storyLineIndex = 0;
}

int isStoryActive() { return currentState == STATE_STORY; }

void updateStory(float dt) {
    if (currentState != STATE_STORY) return;
    storyTimer += dt;
    if (storyTimer > 2.5f && storyLineIndex < totalStoryLines - 1) {
        storyTimer = 0;
        storyLineIndex++;
    }
}

void updateGame(float dt) {
    if (currentState != STATE_FIGHT) return;
    gameTime += dt;
    if (player.stunTimer > 0) player.stunTimer -= dt;
    if (enemy.stunTimer > 0) enemy.stunTimer -= dt;
    if (player.animTimer > 0) player.animTimer -= dt;
    if (enemy.animTimer > 0) enemy.animTimer -= dt;
    if (gameTime - player.lastHitTime > COMBO_TIMEOUT) player.comboCount = 0;

    updateAttack(&player, &enemy, dt);
    updateAttack(&enemy, &player, dt);

    player.blockStamina += 20 * dt;
    if (player.blockStamina > MAX_BLOCK_STAMINA) player.blockStamina = MAX_BLOCK_STAMINA;
    enemy.blockStamina += 15 * dt;
    if (enemy.blockStamina > MAX_BLOCK_STAMINA) enemy.blockStamina = MAX_BLOCK_STAMINA;

    updateEnemyAI(&enemy, &player, dt, eclipseMode);

    if (!player.isDead && player.stunTimer <= 0 && player.attackPhase == ATK_NONE) {
        float move = 0;
        if (leftPressed) move = -1;
        if (rightPressed) move = 1;
        updateMovement(&player, move, dt);
    }

    float minDist = 40;
    if (fabs(player.x - enemy.x) < minDist) {   // fabs works now
        float push = (minDist - fabs(player.x - enemy.x)) * 0.5f;
        if (player.x < enemy.x) { player.x -= push; enemy.x += push; }
        else { player.x += push; enemy.x -= push; }
    }

    updateLimbAngles(&player, dt);
    updateLimbAngles(&enemy, dt);

    if (player.health <= 0 || enemy.health <= 0) {
        if (player.health <= 0)
            saveHighscore(0);
        else
            saveHighscore(player.comboCount);
        currentState = STATE_GAMEOVER;
    }
}

void renderGame() {
    glClear(GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, WIN_WIDTH, WIN_HEIGHT, 0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    drawRect(0, 0, WIN_WIDTH, WIN_HEIGHT, 0.1f, 0.1f, 0.2f);
    drawRect(0, GROUND_Y + 15, WIN_WIDTH, 10, 0.5f, 0.4f, 0.3f);

    if (currentState == STATE_STORY) {
        glColor3f(1,1,1);
        drawText(50, 100, GLUT_BITMAP_HELVETICA_18, storyLines[storyLineIndex]);
        drawText(50, 70, GLUT_BITMAP_HELVETICA_12, "Press ENTER to skip");
    }
    else if (currentState == STATE_MENU) {
        drawText(WIN_WIDTH/2 - 70, 300, GLUT_BITMAP_HELVETICA_18, "AIUB COMBAT");
        drawText(WIN_WIDTH/2 - 90, 260, GLUT_BITMAP_HELVETICA_18, "1. Play Game");
        drawText(WIN_WIDTH/2 - 90, 230, GLUT_BITMAP_HELVETICA_18, "2. View Highscore");
        drawText(WIN_WIDTH/2 - 90, 200, GLUT_BITMAP_HELVETICA_18, "3. Game Guide");
        drawText(WIN_WIDTH/2 - 90, 170, GLUT_BITMAP_HELVETICA_18, "Press 1,2,3 to select");
    }
    else if (currentState == STATE_FIGHT) {
        drawFighter(&player, 1);
        drawFighter(&enemy, 0);
        drawHealthBar(50, 30, 200, 20, player.health, player.maxHealth, 0.8f, 0.2f, 0.2f);
        drawHealthBar(WIN_WIDTH-250, 30, 200, 20, enemy.health, enemy.maxHealth, 0.2f, 0.2f, 0.8f);
        drawHealthBar(50, 55, 200, 10, player.blockStamina, MAX_BLOCK_STAMINA, 0.3f, 0.7f, 1.0f);
        drawHealthBar(WIN_WIDTH-250, 55, 200, 10, enemy.blockStamina, MAX_BLOCK_STAMINA, 0.3f, 0.7f, 1.0f);
        if (player.comboCount > 0) {
            char txt[32];
            sprintf(txt, "Combo x%d", player.comboCount);
            drawText(WIN_WIDTH/2 - 40, 100, GLUT_BITMAP_HELVETICA_18, txt);
        }
        if (eclipseMode) drawText(10, WIN_HEIGHT-30, GLUT_BITMAP_HELVETICA_12, "ECLIPSE ACTIVE");
    }
    else if (currentState == STATE_GAMEOVER) {
        const char* msg = (player.health <= 0) ? "DEFEATED!" : "VICTORY!";
        drawText(WIN_WIDTH/2 - 50, 300, GLUT_BITMAP_HELVETICA_18, msg);
        char scoreText[64];
        sprintf(scoreText, "Highscore: %d", highscore);
        drawText(WIN_WIDTH/2 - 70, 260, GLUT_BITMAP_HELVETICA_18, scoreText);
        drawText(WIN_WIDTH/2 - 100, 220, GLUT_BITMAP_HELVETICA_18, "Press ENTER for menu");
    }
    else if (currentState == STATE_HIGHSCORE) {
        drawText(WIN_WIDTH/2 - 60, 300, GLUT_BITMAP_HELVETICA_18, "HIGHSCORE");
        char hs[32];
        sprintf(hs, "%d", highscore);
        drawText(WIN_WIDTH/2 - 10, 260, GLUT_BITMAP_HELVETICA_18, hs);
        drawText(WIN_WIDTH/2 - 100, 200, GLUT_BITMAP_HELVETICA_12, "Press ESC to return");
    }
    else if (currentState == STATE_GUIDE) {
        drawText(50, 500, GLUT_BITMAP_HELVETICA_18, "GAME GUIDE");
        drawText(50, 460, GLUT_BITMAP_HELVETICA_12, "Story: You are a shadow warrior who freed demons.");
        drawText(50, 430, GLUT_BITMAP_HELVETICA_12, "Defeat enemies to close the Gates of the Void.");
        drawText(50, 400, GLUT_BITMAP_HELVETICA_12, "Controls:");
        drawText(70, 370, GLUT_BITMAP_HELVETICA_12, "A / Left arrow : Move left");
        drawText(70, 340, GLUT_BITMAP_HELVETICA_12, "D / Right arrow: Move right");
        drawText(70, 310, GLUT_BITMAP_HELVETICA_12, "J : Light attack");
        drawText(70, 280, GLUT_BITMAP_HELVETICA_12, "K : Heavy attack");
        drawText(70, 250, GLUT_BITMAP_HELVETICA_12, "Space : Block");
        drawText(70, 220, GLUT_BITMAP_HELVETICA_12, "E : Eclipse mode (harder enemies)");
        drawText(50, 170, GLUT_BITMAP_HELVETICA_12, "Press ESC to return to menu");
    }
    glutSwapBuffers();
}

void handleGameKeyboard(unsigned char key, int x, int y) {
    if (key == 27) {
        if (currentState == STATE_FIGHT) currentState = STATE_MENU;
        else if (currentState == STATE_MENU) exit(0);
        else if (currentState == STATE_GAMEOVER || currentState == STATE_HIGHSCORE || currentState == STATE_GUIDE)
            currentState = STATE_MENU;
        else if (currentState == STATE_STORY) currentState = STATE_MENU;
        return;
    }
    if (key == '\r') {
        if (currentState == STATE_STORY) currentState = STATE_MENU;
        else if (currentState == STATE_MENU) resetGame();
        else if (currentState == STATE_GAMEOVER) currentState = STATE_MENU;
        return;
    }
    if (currentState == STATE_MENU) {
        if (key == '1') resetGame();
        else if (key == '2') currentState = STATE_HIGHSCORE;
        else if (key == '3') currentState = STATE_GUIDE;
    }
    if (currentState == STATE_FIGHT) {
        if (key == 'j' || key == 'J') attemptAttack(&player, &enemy, 0);
        if (key == 'k' || key == 'K') attemptAttack(&player, &enemy, 1);
        if (key == ' ') player.isBlocking = 1;
        if (key == 'e' || key == 'E') eclipseMode = !eclipseMode;
    }
}

void handleGameSpecial(int key, int x, int y, int down) {
    if (currentState != STATE_FIGHT) return;
    if (key == GLUT_KEY_LEFT) leftPressed = down;
    if (key == GLUT_KEY_RIGHT) rightPressed = down;
}

void releaseBlock() {
    player.isBlocking = 0;
}
