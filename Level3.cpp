#include "Level3.h"
#include "GuardAI.h"
#include <cmath>
#include <cstdio>

static Vector2 cameraPosition(int i) {
    if (i == 0)
        return Map::centre(10, 8);

    if (i == 1)
        return Map::centre(15, 8);

    if (i == 2)
        return Map::centre(20, 9);

    return Map::centre(25, 8);
}

static bool cameraActive(int i) {
    if (g.finalArtifact)
        return true;

    if (g.securityMode == 0)
        return true;

    if (g.securityMode == 1)
        return i != 0;

    if (g.securityMode == 2)
        return i != 1;

    return i != 3;
}

static float cameraRange(int i) {
    if (g.finalArtifact)
        return 160.0f;

    if (g.securityMode == 1 && i == 1)
        return 180.0f;

    if (g.securityMode == 2 && i == 2)
        return 180.0f;

    return 145.0f;
}

static Vector2 cameraForward(int i) {
    float angle = 0;

    if (i == 0)
        angle = 90.0f;
    else if (i == 1)
        angle = 90.0f;
    else if (i == 2)
        angle = 180.0f;
    else
        angle = 180.0f;

    if ((i == 1 && g.securityMode == 1) ||
        (i == 2 && g.securityMode == 2) || g.finalArtifact) {
        angle += sinf(g.cameraSweep * 1.4f + i) * 55.0f;
    }

    return { cosf(angle * DEG2RAD), sinf(angle * DEG2RAD) };
}

static bool inCover(Vector2 point) {
    const int xs[] = { 5, 10, 14, 19, 24 };
    const int ys[] = { 11, 11, 9, 11, 10 };

    for (int i = 0; i < 5; i++) {
        if (distanceTo(point, Map::centre(xs[i], ys[i])) < 31.0f)
            return true;
    }

    return false;
}

static void setHint(int code) {
    g.hintCode = code;
    g.hintTime = 3.0f;
}

static void updateGates() {
    g.map.setVaultGate(0, g.securityMode == 1 || g.westRelay);
    g.map.setVaultGate(1, g.securityMode == 2 || g.archiveRelay);
    g.map.setVaultGate(2, (g.westRelay && g.archiveRelay && g.securityMode == 3) || g.finalArtifact);
}

void resetLevel3() {
    g.securityMode = 0;
    g.westRelay = false;
    g.archiveRelay = false;
    g.finalArtifact = false;
    g.escapeTimer = 70.0f;
    g.cameraSweep = 0.0f;
    g.hintTime = 0.0f;
    g.hintCode = 0;

    Vector2 p = g.player.getPosition();

    g.dronePosition = { p.x, p.y - 24.0f };

    updateGates();
}

void interactLevel3() {
    Vector2 p = g.player.getPosition();

    if (!g.westRelay && distanceTo(p, Map::centre(14, 10)) < 67.0f) {
        if (g.securityMode == 1) {
            g.westRelay = true;
            playGameSound(0);
            setHint(4);
        } else {
            setHint(1);
        }
    } else if (!g.archiveRelay && distanceTo(p, Map::centre(19, 10)) < 67.0f) {
        if (g.securityMode == 2 && g.westRelay) {
            g.archiveRelay = true;
            playGameSound(0);
            setHint(5);
        } else {
            setHint(2);
        }
    } else if (!g.finalArtifact && distanceTo(p, Map::centre(25, 7)) < 85.0f) {
        if (g.westRelay && g.archiveRelay && g.securityMode == 3) {
            g.finalArtifact = true;
            g.escapeTimer = 70.0f;
            playGameSound(1);
            setHint(6);
            updateGates();
        } else {
            setHint(3);
        }
    } else if (g.finalArtifact && distanceTo(p, Map::centre(2, 9)) < 65.0f) {
        g.retryScene = LEVEL3;
        g.scene = LEVEL_COMPLETE;
        playGameSound(3);
    } else if (!g.finalArtifact &&
               (distanceTo(p, Map::centre(10, 6)) < 70.0f ||
                distanceTo(p, Map::centre(15, 6)) < 70.0f ||
                distanceTo(p, Map::centre(20, 7)) < 70.0f)) {
        g.securityMode = (g.securityMode + 1) % 4;
        playGameSound(0);
        updateGates();
        setHint(7);
    }
}

void updateLevel3(float dt) {
    g.cameraSweep += dt;

    if (g.hintTime > 0)
        g.hintTime -= dt;

    Vector2 player = g.player.getPosition();

    float dx = player.x - g.dronePosition.x;
    float dy = player.y - 24.0f - g.dronePosition.y;

    float distance = sqrtf(dx * dx + dy * dy);
    float speed = g.finalArtifact ? 56.0f : 33.0f;

    if (distance > 1.0f) {
        float step = fminf(distance, speed * dt);

        g.dronePosition.x += dx / distance * step;
        g.dronePosition.y += dy / distance * step;
    }

    if (g.finalArtifact) {
        g.escapeTimer -= dt;

        if (g.escapeTimer <= 0) {
            g.escapeTimer = 0;
            g.retryScene = LEVEL3;
            g.scene = GAME_OVER;
            playGameSound(4);
        }
    }
}

bool level3Detected() {
    Vector2 player = g.player.getPosition();
    Vector2 spotlight = { g.dronePosition.x, g.dronePosition.y + 24.0f };

    if (distanceTo(spotlight, player) < 66.0f && !inCover(player)) {
        return true;
    }

    for (int i = 0; i < 4; i++) {
        if (!cameraActive(i))
            continue;

        Vector2 camera = cameraPosition(i);

        if (insideVision(camera, cameraForward(i), player, cameraRange(i)) &&
            !g.map.blocksSight(camera, player)) {
            return true;
        }
    }

    return false;
}

bool blockedByLevel3Props(Rectangle box) {
    return false;
}

void renderLevel3() {
    g.map.render(false);

    const int xs[] = { 5, 10, 14, 19, 24 };
    const int ys[] = { 11, 11, 9, 11, 10 };

    for (int i = 0; i < 5; i++) {
        DrawCircleV(Map::centre(xs[i], ys[i]), 31, { 22, 27, 49, 195 });
    }

    Vector2 west = Map::centre(14, 10);
    Vector2 east = Map::centre(19, 10);

    DrawRectangle((int)west.x - 15, (int)west.y - 15, 30, 30,
                  g.westRelay ? GREEN : Color{ 100, 185, 245, 255 });

    DrawRectangle((int)east.x - 15, (int)east.y - 15, 30, 30,
                  g.archiveRelay ? GREEN : Color{ 100, 185, 245, 255 });

    DrawText("1", (int)west.x - 5, (int)west.y - 10, 19, Color{ 15, 20, 25, 255 });
    DrawText("2", (int)east.x - 5, (int)east.y - 10, 19, Color{ 15, 20, 25, 255 });

    drawImageAt(g.securityConsole, 10, 6, 50, 49);
    drawImageAt(g.securityConsole, 15, 6, 50, 49);
    drawImageAt(g.securityConsole, 20, 7, 50, 49);

    for (int i = 0; i < 4; i++) {
        Vector2 p = cameraPosition(i);

        if (cameraActive(i)) {
            drawVision(p, cameraForward(i), cameraRange(i), { 242, 61, 61, 72 });
        }

        int x = i == 0 ? 10 : i == 1 ? 15 : i == 2 ? 20 : 25;
        int y = i == 0 ? 8 : i == 1 ? 8 : i == 2 ? 9 : 8;

        drawImageAt(g.securityCamera, x, y, 33, 33);

        if (!cameraActive(i))
            DrawCircleV(p, 5, GREEN);
    }

    if (!g.finalArtifact) {
        drawImageAt(g.vaultArtifact, 25, 7, 57, 62);

        Vector2 a = Map::centre(25, 7);

        if (distanceTo(g.player.getPosition(), a) < 85) {
            DrawText("E: TAKE TREASURE", (int)a.x - 73, (int)a.y + 38, 16, Color{ 250, 200, 72, 255 });
        }
    } else {
        Vector2 exit = Map::centre(2, 9);

        DrawRectangle((int)exit.x - 29, (int)exit.y - 18, 58, 36, { 25, 135, 78, 210 });
        DrawText("EXIT", (int)exit.x - 23, (int)exit.y - 9, 18, WHITE);
    }

    Vector2 beam = { g.dronePosition.x, g.dronePosition.y + 24.0f };

    DrawCircleV(beam, 66.0f, { 255, 197, 51, 48 });

    DrawTexturePro(g.securityDrone,
        { 0, 0, (float)g.securityDrone.width, (float)g.securityDrone.height },
        { g.dronePosition.x - 27, g.dronePosition.y - 27, 54, 54 },
        { 0, 0 }, 0, WHITE);

    g.player.render();

    const char *modes[] = {
        "MODE 0: ALL ACTIVE",
        "MODE 1: A OFF / B BOOST",
        "MODE 2: B OFF / C BOOST",
        "MODE 3: D OFF / VAULT"
    };

    drawTextAt(modes[g.securityMode], 365, 46, 16, YELLOW);

    if (!g.westRelay) {
        drawTextAt("RELAY 1: MODE 1", 350, 73, 17, Color{ 100, 185, 245, 255 });
    } else if (!g.archiveRelay) {
        drawTextAt("RELAY 2: MODE 2", 350, 73, 17, Color{ 100, 185, 245, 255 });
    } else if (!g.finalArtifact) {
        drawTextAt("VAULT: MODE 3", 350, 73, 17, Color{ 250, 200, 72, 255 });
    }

    if (g.hintTime > 0) {
        const char *messages[] = {
            "",
            "RELAY 1 REQUIRES MODE 1",
            "RELAY 2 REQUIRES RELAY 1 AND MODE 2",
            "VAULT REQUIRES BOTH RELAYS AND MODE 3",
            "RELAY 1 CONNECTED",
            "RELAY 2 CONNECTED",
            "TREASURE TAKEN - ESCAPE!",
            "CAMERAS REROUTED"
        };

        drawTextAt(messages[g.hintCode], 350, 98, 17, WHITE);
    }

    if (g.finalArtifact) {
        char timer[40];

        snprintf(timer, sizeof(timer), "ESCAPE: %02d", (int)ceilf(g.escapeTimer));

        drawTextAt(timer, 995, 46, 19, RED);
    }
}
