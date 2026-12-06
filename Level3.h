#ifndef LEVEL3_H
#define LEVEL3_H

#include "GameData.h"

void resetLevel3();
void interactLevel3();
void updateLevel3(float dt);
void renderLevel3();

bool level3Detected();
bool blockedByLevel3Props(Rectangle box);

#endif
