#include "Level2.h"
#include "GuardAI.h"

void resetLevel2() {
    g.distractionUsed = false;
    g.alarmCooldown = 0.0f;
    g.investigationTime = 0.0f;
    g.alarmFlash = 0.0f;

    g.map.setDoorBOpen(false);
    StopSound(g.sounds[5]);
}

void interactLevel2() {
    Vector2 p = g.player.getPosition();

    if (distanceTo(p, Map::centre(10, 3)) < 65.0f &&
        g.alarmCooldown <= 0.0f && g.guardState == PATROLLING) {
        g.distractionUsed = true;
        g.alarmCooldown = 30.0f;
        g.guardState = INVESTIGATING;

        g.guardPath[0] = 0;
        g.guardPath[1] = 0;

        g.alarmFlash = 0.0f;
        g.map.setDoorBOpen(true);

        playGameSound(0);

        playGameSound(5);
    } else if (g.distractionUsed && distanceTo(p, Map::centre(25, 10)) < 65.0f) {
        StopSound(g.sounds[5]);

        playGameSound(3);

        g.scene = LEVEL3_INTRO;
        g.retryScene = LEVEL3;
        g.player.setMovement({ 0, 0 });
    }
}

void updateLevel2(float dt) {
    if (g.alarmCooldown > 0.0f) {
        g.alarmCooldown -= dt;

        if (g.alarmCooldown < 0.0f)
            g.alarmCooldown = 0.0f;
    }

    g.alarmFlash += dt;

    bool ringing = g.guardState != PATROLLING;

    g.map.setDoorBOpen(ringing);

    if (ringing) {
        if (!IsSoundPlaying(g.sounds[5]))
            PlaySound(g.sounds[5]);
    } else {
        if (IsSoundPlaying(g.sounds[5]))
            StopSound(g.sounds[5]);
    }
}

bool blockedByLevel2Props(Rectangle box) {
    Vector2 c = Map::centre(10, 3);

    return CheckCollisionRecs(box, { c.x - 21, c.y - 18, 42, 36 });
}

void renderLevel2() {
    g.map.render(true);

    drawImageAt(g.alarmConsole, 10, 3, 58, 54);
    drawImageAt(g.painting, 11, 2, 65, 40);
    drawImageAt(g.display, 11, 7, 60, 52);
    drawImageAt(g.display, 15, 7, 60, 52);
    drawImageAt(g.display, 17, 11, 60, 52);
    drawImageAt(g.plant, 5, 10, 38, 40);
    drawImageAt(g.plant, 9, 4, 38, 40);

    Vector2 beacon = Map::centre(24, 3);
    bool ringing = g.guardState != PATROLLING;

    if (ringing && ((int)(g.alarmFlash * 4) % 2 == 0)) {
        DrawCircleV(beacon, 33, { 255, 45, 45, 70 });
    }

    drawImageAt(g.alarmSiren, 24, 3, 42, 45);

    Vector2 exitPosition = Map::centre(25, 10);

    DrawRectangle((int)exitPosition.x - 27, (int)exitPosition.y - 19, 54, 38, { 25, 115, 72, 205 });
    DrawText("EXIT", (int)exitPosition.x - 21, (int)exitPosition.y - 9, 17, WHITE);

    if (ringing) {
        drawTextAt("STORAGE FIRE ALARM - EMERGENCY PASSAGE OPEN", 430, 46, 16, YELLOW);
    } else if (g.distractionUsed) {
        drawTextAt("GUARDS RETURNED - REACTIVATE THE CONSOLE", 430, 46, 16, YELLOW);
    }

    drawGuardVision(3, true);

    for (int i = 0; i < 3; i++)
        g.guards[i].render();

    g.player.render();
}
