#ifndef GUARD_AI_H
#define GUARD_AI_H

#include "GameData.h"

void resetGuards(int level);
void updateGuards(float deltaTime);
bool guardSeesPlayer(int i, Vector2 player);
void drawGuardVision(int count, bool active);
bool insideVision(Vector2 source, Vector2 direction, Vector2 point, float range);
void drawVision(Vector2 position, Vector2 forward, float range, Color color);

#endif
