#include "Fighter.h"
#include "Utils.h"
#include <math.h>
#include <stdlib.h>
#include <stdio.h>

#define PI 3.14159265f

void initFighter(Fighter* f, float startX) {
    f->x = startX;
    f->y = GROUND_Y;
    f->facing = (startX < WIN_WIDTH/2) ? 1.0f : -1.0f;
    f->health = 100;
    f->maxHealth = 100;
    f->blockStamina = MAX_BLOCK_STAMINA;
    f->animState = ANIM_IDLE;
    f->animTimer = 0;
    f->attackPhase = ATK_NONE;
    f->attackTimer = 0;
    f->comboCount = 0;
    f->lastHitTime = 0;
    f->stunTimer = 0;
    f->isBlocking = 0;
    f->isDead = 0;
    f->shoulderAngle = 0;
    f->elbowAngle = 0;
    f->hipAngle = 0;
    f->kneeAngle = 0;
    f->weaponAngle = 0;
}

void applyDamage(Fighter* target, int damage, float knockbackDir) {
    if (target->isBlocking && target->blockStamina > 0) {
        damage = (int)(damage * BLOCK_DAMAGE_REDUCTION);
        target->blockStamina -= BLOCK_DRAIN_PER_HIT;
        if (target->blockStamina < 0) target->blockStamina = 0;
        if (target->blockStamina <= 0) {
            target->stunTimer = STUN_DURATION * 1.5f;
            target->isBlocking = 0;
        }
    } else {
        target->stunTimer = STUN_DURATION;
    }
    target->health -= damage;
    if (target->health <= 0) {
        target->health = 0;
        target->isDead = 1;
        target->animState = ANIM_DEAD;
    } else {
        target->animState = ANIM_HURT;
        target->animTimer = 0.2f;
    }
    target->x += knockbackDir * 20;
    if (target->x < 50) target->x = 50;
    if (target->x > WIN_WIDTH - 50) target->x = WIN_WIDTH - 50;
}

void attemptAttack(Fighter* attacker, Fighter* target, int isHeavy) {
    if (attacker->attackPhase != ATK_NONE) return;
    if (attacker->stunTimer > 0) return;
    if (attacker->isDead) return;
    if (isHeavy) {
        attacker->attackPhase = ATK_STARTUP;
        attacker->attackTimer = HEAVY_STARTUP;
        attacker->animState = ANIM_HEAVY_ATK;
    } else {
        attacker->attackPhase = ATK_STARTUP;
        attacker->attackTimer = LIGHT_STARTUP;
        attacker->animState = ANIM_LIGHT_ATK;
    }
}

void updateAttack(Fighter* attacker, Fighter* target, float dt) {
    if (attacker->attackPhase == ATK_NONE) return;
    attacker->attackTimer -= dt;
    if (attacker->attackPhase == ATK_STARTUP && attacker->attackTimer <= 0) {
        attacker->attackPhase = ATK_ACTIVE;
        attacker->attackTimer = (attacker->animState == ANIM_LIGHT_ATK) ? LIGHT_ACTIVE : HEAVY_ACTIVE;
        // Arm swing during attack
        attacker->shoulderAngle = (attacker->facing == 1) ? -1.5f : 1.5f;
        attacker->elbowAngle = 1.2f;
    }
    else if (attacker->attackPhase == ATK_ACTIVE && attacker->attackTimer <= 0) {
        float dx = fabs(attacker->x - target->x);
        if (dx < 70 && !target->isDead) {
            int damage = (attacker->animState == ANIM_LIGHT_ATK) ? LIGHT_DAMAGE : HEAVY_DAMAGE;
            float dir = (attacker->x < target->x) ? 1.0f : -1.0f;
            applyDamage(target, damage, dir);
            attacker->comboCount++;
            attacker->lastHitTime = glutGet(GLUT_ELAPSED_TIME)/1000.0f;
        }
        attacker->attackPhase = ATK_RECOVERY;
        attacker->attackTimer = (attacker->animState == ANIM_LIGHT_ATK) ? LIGHT_RECOVERY : HEAVY_RECOVERY;
    }
    else if (attacker->attackPhase == ATK_RECOVERY && attacker->attackTimer <= 0) {
        attacker->attackPhase = ATK_NONE;
        attacker->animState = ANIM_IDLE;
        attacker->shoulderAngle = 0;
        attacker->elbowAngle = 0;
    }
}

void updateMovement(Fighter* f, float move, float dt) {
    if (f->stunTimer > 0 || f->attackPhase != ATK_NONE || f->isDead) return;
    float speed = (move != 0) ? 200.0f : 0.0f;
    f->x += move * speed * dt;
    if (f->x < 50) f->x = 50;
    if (f->x > WIN_WIDTH - 50) f->x = WIN_WIDTH - 50;
    if (move != 0) {
        f->facing = (move > 0) ? 1.0f : -1.0f;
        if (f->stunTimer <= 0 && f->attackPhase == ATK_NONE) {
            f->animState = ANIM_WALK;
            static float walkCycle = 0;
            walkCycle += dt * 10;
            f->shoulderAngle = sin(walkCycle) * 0.8f;
            f->elbowAngle = sin(walkCycle) * 0.5f;
            f->hipAngle = sin(walkCycle) * 0.5f;
            f->kneeAngle = sin(walkCycle) * 0.3f;
        }
    } else {
        if (f->animState == ANIM_WALK && f->stunTimer <= 0 && f->attackPhase == ATK_NONE) {
            f->animState = ANIM_IDLE;
            f->shoulderAngle = 0;
            f->elbowAngle = 0;
            f->hipAngle = 0;
            f->kneeAngle = 0;
        }
    }
}

void updateEnemyAI(Fighter* enemy, Fighter* player, float dt, int eclipseMode) {
    if (enemy->isDead || enemy->stunTimer > 0 || enemy->attackPhase != ATK_NONE) return;
    float dx = player->x - enemy->x;
    float dist = fabs(dx);
    if (dist > 80) {
        float dir = (dx > 0) ? 1.0f : -1.0f;
        updateMovement(enemy, dir, dt);
    } else {
        updateMovement(enemy, 0, dt);
        if (dist < 100) {
            if (rand() % 100 < 70) attemptAttack(enemy, player, 0);
            else attemptAttack(enemy, player, 1);
        }
    }
    if (player->attackPhase == ATK_ACTIVE && enemy->stunTimer <= 0 && enemy->blockStamina > 0 && !enemy->isDead) {
        enemy->isBlocking = 1;
        enemy->animState = ANIM_BLOCK;
        enemy->shoulderAngle = 0.5f;
        enemy->elbowAngle = -0.3f;
    } else {
        if (enemy->isBlocking) enemy->isBlocking = 0;
        if (enemy->animState == ANIM_BLOCK && enemy->stunTimer <= 0) {
            enemy->animState = ANIM_IDLE;
            enemy->shoulderAngle = 0;
            enemy->elbowAngle = 0;
        }
    }
}

void drawLimb(float x, float y, float length, float angle, float thickness, float r, float g, float b) {
    glColor3f(r, g, b);
    float endX = x + cos(angle) * length;
    float endY = y + sin(angle) * length;
    glLineWidth(thickness);
    glBegin(GL_LINES);
    glVertex2f(x, y);
    glVertex2f(endX, endY);
    glEnd();
    glPointSize(thickness);
    glBegin(GL_POINTS);
    glVertex2f(x, y);
    glEnd();
}

void drawFighter(Fighter* f, int isPlayer) {
    float x = f->x, y = f->y - 30;
    float r, g, b;
    if (f->isDead) { r = 0.3f; g = 0.3f; b = 0.3f; }
    else if (f->animState == ANIM_HURT) { r = 1.0f; g = 0.5f; b = 0.0f; }
    else if (f->animState == ANIM_BLOCK) { r = 0.2f; g = 0.6f; b = 1.0f; }
    else { r = isPlayer ? 0.9f : 0.2f; g = 0.2f; b = isPlayer ? 0.2f : 0.9f; }
    
    float hipX = x, hipY = y;
    float torsoLength = 30;
    drawRect(hipX - 12, hipY - torsoLength, 24, torsoLength, r, g, b);
    
    glColor3f(0.9f, 0.8f, 0.7f);
    float headX = hipX, headY = hipY - torsoLength - 10;
    glBegin(GL_TRIANGLE_FAN);
    for (int i = 0; i <= 20; i++) {
        float angle = 2 * 3.14159f * i / 20;
        glVertex2f(headX + cos(angle)*12, headY + sin(angle)*12);
    }
    glEnd();
    
    float legAngleLeft = -0.3f + f->hipAngle;
    float legAngleRight = 0.3f - f->hipAngle;
    float kneeAngleLeft = 0.2f + f->kneeAngle;
    float kneeAngleRight = 0.2f - f->kneeAngle;
    
    float kneeLX = hipX + cos(legAngleLeft) * 25;
    float kneeLY = hipY + sin(legAngleLeft) * 25;
    drawLimb(hipX, hipY, 25, legAngleLeft, 8, r, g, b);
    drawLimb(kneeLX, kneeLY, 25, legAngleLeft + kneeAngleLeft, 6, r, g, b);
    
    float kneeRX = hipX + cos(legAngleRight) * 25;
    float kneeRY = hipY + sin(legAngleRight) * 25;
    drawLimb(hipX, hipY, 25, legAngleRight, 8, r, g, b);
    drawLimb(kneeRX, kneeRY, 25, legAngleRight + kneeAngleRight, 6, r, g, b);
    
    float shoulderX = hipX, shoulderY = hipY - 20;
    float armAngleLeft = (f->facing == 1 ? 0.5f : -0.5f) + f->shoulderAngle;
    float armAngleRight = (f->facing == 1 ? -0.5f : 0.5f) - f->shoulderAngle;
    
    float elbowLX = shoulderX + cos(armAngleLeft) * 20;
    float elbowLY = shoulderY + sin(armAngleLeft) * 20;
    drawLimb(shoulderX, shoulderY, 20, armAngleLeft, 6, r, g, b);
    float handLX = elbowLX + cos(armAngleLeft + f->elbowAngle) * 18;
    float handLY = elbowLY + sin(armAngleLeft + f->elbowAngle) * 18;
    drawLimb(elbowLX, elbowLY, 18, armAngleLeft + f->elbowAngle, 5, r, g, b);
    
    float elbowRX = shoulderX + cos(armAngleRight) * 20;
    float elbowRY = shoulderY + sin(armAngleRight) * 20;
    drawLimb(shoulderX, shoulderY, 20, armAngleRight, 6, r, g, b);
    float handRX = elbowRX + cos(armAngleRight - f->elbowAngle) * 18;
    float handRY = elbowRY + sin(armAngleRight - f->elbowAngle) * 18;
    drawLimb(elbowRX, elbowRY, 18, armAngleRight - f->elbowAngle, 5, r, g, b);
    
    glColor3f(0.7f, 0.7f, 0.9f);
    float weaponAngle = (f->facing == 1 ? -0.2f : 0.2f) + (f->animState == ANIM_LIGHT_ATK ? 1.0f : 0.0f);
    float bladeX = handRX + cos(weaponAngle) * 15;
    float bladeY = handRY + sin(weaponAngle) * 15;
    glLineWidth(4);
    glBegin(GL_LINES);
    glVertex2f(handRX, handRY);
    glVertex2f(bladeX, bladeY);
    glEnd();
    drawRect(handRX-2, handRY-2, 4, 8, 0.5f, 0.3f, 0.1f);
}

void updateLimbAngles(Fighter* f, float dt) {
    if (f->animState == ANIM_IDLE && f->attackPhase == ATK_NONE && f->stunTimer <= 0) {
        f->shoulderAngle *= 0.95f;
        f->elbowAngle *= 0.95f;
        f->hipAngle *= 0.95f;
        f->kneeAngle *= 0.95f;
    }
}
