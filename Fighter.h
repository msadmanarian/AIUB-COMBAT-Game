#ifndef FIGHTER_H
#define FIGHTER_H
#include "Constants.h"

typedef struct {
    float x, y;
    float facing;
    float health, maxHealth;
    float blockStamina;
    AnimationState animState;
    float animTimer;
    AttackPhase attackPhase;
    float attackTimer;
    int comboCount;
    float lastHitTime;
    float stunTimer;
    int isBlocking;
    int isDead;
    
    // Limb angles (radians)
    float shoulderAngle, elbowAngle;
    float hipAngle, kneeAngle;
    float weaponAngle;
} Fighter;

void initFighter(Fighter* f, float startX);
void applyDamage(Fighter* target, int damage, float knockbackDir);
void attemptAttack(Fighter* attacker, Fighter* target, int isHeavy);
void updateAttack(Fighter* attacker, Fighter* target, float dt);
void updateMovement(Fighter* f, float move, float dt);
void updateEnemyAI(Fighter* enemy, Fighter* player, float dt, int eclipseMode);
void drawFighter(Fighter* f, int isPlayer);
void updateLimbAngles(Fighter* f, float dt);

#endif