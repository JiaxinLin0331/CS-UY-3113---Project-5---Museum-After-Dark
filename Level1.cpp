#include "Level1.h"
#include "GuardAI.h"

void resetLevel1() {
    g.switchA = false;
    g.switchB = false;
    g.hasArtifact = false;
    g.cameraTime = 0;
    g.map.setDoorAOpen(false);
    g.map.setDoorBOpen(false);
}

void interactLevel1() {
    Vector2 p = g.player.getPosition();

    if (!g.switchA && distanceTo(p, Map::centre(7, 3)) < 65) {
        g.switchA = true;
        g.map.setDoorAOpen(true);
        playGameSound(0);
    } else if (g.switchA && !g.switchB && distanceTo(p, Map::centre(19, 12)) < 65) {
        g.switchB = true;
        g.map.setDoorBOpen(true);
        playGameSound(0);
    } else if (g.switchB && !g.hasArtifact && distanceTo(p, Map::centre(24, 7)) < 68) {
        g.hasArtifact = true;
        playGameSound(1);
    } else if (g.hasArtifact && distanceTo(p, Map::centre(25, 12)) < 60) {
        // Show the story and rules before starting Level 2.
        g.scene = LEVEL2_INTRO;
        g.retryScene = LEVEL2;
        g.player.setMovement({ 0, 0 });
        playGameSound(3);
    }
}

void updateLevel1(float dt) {
    g.cameraTime += dt;
}

bool blockedByLevel1Props(Rectangle box) {
    const int x[] = { 7, 13, 18, 12, 16, 16 };
    const int y[] = { 8, 5, 5, 11, 12, 8 };
    const float w[] = { 54, 50, 50, 50, 50, 36 };
    const float h[] = { 28, 38, 38, 38, 38, 40 };

    for (int i = 0; i < 6; i++) {
        Vector2 c = Map::centre(x[i], y[i]);

        if (CheckCollisionRecs(box, { c.x - w[i] / 2, c.y - h[i] / 2, w[i], h[i] }))
            return true;
    }

    return false;
}

void renderLevel1() {
    bool lights = g.switchA && !g.switchB;

    g.map.render(lights);

    drawImageAt(g.desk, 7, 8, 74, 50);
    drawImageAt(g.plant, 5, 6, 40, 42);
    drawImageAt(g.plant, 9, 12, 40, 42);
    drawImageAt(g.display, 13, 5, 72, 65);
    drawImageAt(g.display, 18, 5, 72, 65);
    drawImageAt(g.display, 12, 11, 72, 65);
    drawImageAt(g.display, 16, 12, 72, 65);
    drawImageAt(g.statue, 16, 8, 62, 72);
    drawImageAt(g.switchA ? g.switchOn : g.switchOff, 7, 3, 28, 38);
    drawImageAt(g.switchB ? g.switchOn : g.switchOff, 19, 12, 28, 38);

    if (!g.hasArtifact)
        drawImageAt(g.artifact, 24, 7, 52, 57);

    drawImageAt(g.hasArtifact ? g.doorOpen : g.doorClosed, 25, 12, 54, 56);

    if (!lights) {
        Vector2 origin = Map::centre(11, 3);
        DrawRectangleRec({ origin.x - 21, origin.y - 21, 420, 462 }, { 12, 15, 48, 90 });
    }

    drawGuardVision(2, lights);

    Vector2 camera = Map::centre(22, 8);
    Vector2 direction = ((int)(g.cameraTime / 2.0f) % 2 == 0) ? Vector2{ 0, 1 } : Vector2{ 1, 0 };

    drawVision(camera, direction, 108, { 230, 180, 70, 65 });
    DrawCircleV(camera, 8, DARKGRAY);
    DrawCircleV(camera, 4, RED);

    g.guards[0].render();
    g.guards[1].render();
    g.player.render();
}
