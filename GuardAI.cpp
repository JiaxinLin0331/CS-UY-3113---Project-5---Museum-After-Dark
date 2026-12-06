#include "GuardAI.h"
#include <cmath>

const float VIEW_DISTANCE = 145.0f;
const float VIEW_ANGLE = 60.0f;

static Vector2 forward(int i) {
    if (g.scene == LEVEL1 || (g.scene == GAME_OVER && g.retryScene == LEVEL1)) {
        if (i == 0)
            return { (float)g.guardSteps[0], 0 };

        return { 0, (float)g.guardSteps[1] };
    }

    if (i == 2)
        return { 0, (float)g.guardSteps[2] };

    switch (g.guards[i].getDirection()) {
        case DOWN: return { 0, 1 };
        case LEFT: return { -1, 0 };
        case UP: return { 0, -1 };
        default: return { 1, 0 };
    }
}

bool insideVision(Vector2 source, Vector2 direction, Vector2 point, float range) {
    float dx = point.x - source.x;
    float dy = point.y - source.y;

    float length = sqrtf(dx * dx + dy * dy);
    float directionLength = sqrtf(direction.x * direction.x + direction.y * direction.y);

    if (length < 0.001f || length > range || directionLength < 0.001f)
        return false;

    float dot = (dx * direction.x + dy * direction.y) / (length * directionLength);

    return dot >= cosf(30.0f * DEG2RAD);
}

void drawVision(Vector2 position, Vector2 forwardVector, float range, Color color) {
    float angle = atan2f(forwardVector.y, forwardVector.x) * RAD2DEG;

    DrawCircleSector(position, range, angle - VIEW_ANGLE / 2.0f, angle + VIEW_ANGLE / 2.0f, 24, color);
}

void resetGuards(int level) {
    for (int i = 0; i < 3; i++)
        g.guards[i].setMovement({ 0, 0 });

    g.guardSteps[0] = 1;
    g.guardSteps[1] = 1;
    g.guardSteps[2] = -1;

    g.guardState = PATROLLING;
    g.guardPath[0] = 0;
    g.guardPath[1] = 0;

    if (level == 1) {
        g.guards[0].setPosition(Map::centre(13, 7));
        g.guards[1].setPosition(Map::centre(18, 9));
    } else {
        g.guards[0].setPosition(Map::centre(20, 8));
        g.guards[0].setDirection(UP);

        g.guards[1].setPosition(Map::centre(22, 9));
        g.guards[1].setDirection(LEFT);

        g.guards[2].setPosition(Map::centre(8, 8));
        g.guards[2].setDirection(UP);
    }
}

static bool moveGuardTo(int i, Vector2 target, float dt) {
    Vector2 position = g.guards[i].getPosition();

    float dx = target.x - position.x;
    float dy = target.y - position.y;
    float length = sqrtf(dx * dx + dy * dy);

    if (length <= GUARD_SPEED * dt + 0.2f) {
        g.guards[i].setPosition(target);
        g.guards[i].setMovement({ 0, 0 });
        return true;
    }

    g.guards[i].setMovement({ dx / length, dy / length });
    g.guards[i].update(dt);

    return false;
}

static Vector2 investigationPoint(int i, int step) {
    if (i == 0) {
        if (step == 0)
            return Map::centre(20, 8);

        if (step == 1)
            return Map::centre(20, 6);

        if (step == 2)
            return Map::centre(22, 6);

        if (step == 3)
            return Map::centre(22, 4);

        return Map::centre(23, 4);
    }

    if (step == 0)
        return Map::centre(22, 9);

    if (step == 1)
        return Map::centre(22, 6);

    if (step == 2)
        return Map::centre(22, 4);

    return Map::centre(25, 4);
}

static int waypointCount(int i) {
    return i == 0 ? 5 : 4;
}

void updateGuards(float dt) {
    if (g.scene == LEVEL1) {
        Vector2 a = g.guards[0].getPosition();

        if (a.x >= Map::centre(19, 7).x)
            g.guardSteps[0] = -1;

        if (a.x <= Map::centre(13, 7).x)
            g.guardSteps[0] = 1;

        g.guards[0].setMovement({ (float)g.guardSteps[0], 0 });
        g.guards[0].update(dt);

        Vector2 b = g.guards[1].getPosition();

        if (b.y >= Map::centre(18, 12).y)
            g.guardSteps[1] = -1;

        if (b.y <= Map::centre(18, 9).y)
            g.guardSteps[1] = 1;

        g.guards[1].setMovement({ 0, (float)g.guardSteps[1] });
        g.guards[1].update(dt);

        return;
    }

    Vector2 side = g.guards[2].getPosition();

    if (side.y >= Map::centre(8, 10).y)
        g.guardSteps[2] = -1;

    if (side.y <= Map::centre(8, 6).y)
        g.guardSteps[2] = 1;

    g.guards[2].setMovement({ 0, (float)g.guardSteps[2] });
    g.guards[2].update(dt);

    if (g.guardState == PATROLLING) {
        Vector2 p = g.guards[0].getPosition();

        if (p.y >= Map::centre(20, 10).y)
            g.guardSteps[0] = -1;

        if (p.y <= Map::centre(20, 7).y)
            g.guardSteps[0] = 1;

        g.guards[0].setMovement({ 0, (float)g.guardSteps[0] });
        g.guards[0].update(dt);

        g.guards[1].setMovement({ 0, 0 });
    } else if (g.guardState == INVESTIGATING || g.guardState == RETURNING) {
        bool finished = true;

        for (int i = 0; i < 2; i++) {
            int end = waypointCount(i);

            if (g.guardState == INVESTIGATING) {
                if (g.guardPath[i] < end &&
                    moveGuardTo(i, investigationPoint(i, g.guardPath[i]), dt)) {
                    g.guardPath[i]++;
                }

                if (g.guardPath[i] < end)
                    finished = false;
            } else {
                if (g.guardPath[i] >= 0 &&
                    moveGuardTo(i, investigationPoint(i, g.guardPath[i]), dt)) {
                    g.guardPath[i]--;
                }

                if (g.guardPath[i] >= 0)
                    finished = false;
            }
        }

        if (finished && g.guardState == INVESTIGATING) {
            g.guardState = WAITING;
            g.investigationTime = 15.0f;
        } else if (finished) {
            g.guardState = PATROLLING;

            g.guards[0].setPosition(Map::centre(20, 8));
            g.guards[0].setMovement({ 0, 0 });

            g.guards[1].setPosition(Map::centre(22, 9));
            g.guards[1].setMovement({ 0, 0 });
            g.guards[1].setDirection(LEFT);
        }
    } else if (g.guardState == WAITING) {
        g.investigationTime -= dt;

        g.guards[0].setMovement({ 0, 0 });
        g.guards[1].setMovement({ 0, 0 });

        if (g.investigationTime <= 0) {
            g.guardState = RETURNING;
            g.guardPath[0] = 4;
            g.guardPath[1] = 3;
        }
    }
}

bool guardSeesPlayer(int i, Vector2 player) {
    return insideVision(g.guards[i].getPosition(), forward(i), player, VIEW_DISTANCE) &&
           !g.map.blocksSight(g.guards[i].getPosition(), player);
}

void drawGuardVision(int count, bool active) {
    if (!active)
        return;

    for (int i = 0; i < count; i++) {
        drawVision(g.guards[i].getPosition(), forward(i), VIEW_DISTANCE, { 220, 60, 55, 65 });
    }
}
