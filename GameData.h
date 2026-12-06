#ifndef GAME_DATA_H
#define GAME_DATA_H

#include "raylib.h"
#include "Entity.h"
#include "Map.h"
#include "Scene.h"

enum GuardState {
    PATROLLING,
    INVESTIGATING,
    WAITING,
    RETURNING
};

struct GameData {
    SceneType scene = MENU;
    SceneType retryScene = LEVEL1;

    Map map;
    Entity player;
    Entity guards[3];

    Texture2D display = { 0 }, desk = { 0 };
    Texture2D plant = { 0 }, statue = { 0 };
    Texture2D artifact = { 0 };
    Texture2D switchOn = { 0 }, switchOff = { 0 };
    Texture2D doorClosed = { 0 }, doorOpen = { 0 };
    Texture2D painting = { 0 };
    Texture2D alarmConsole = { 0 }, alarmSiren = { 0 };

    Texture2D securityCamera = { 0 };
    Texture2D securityDrone = { 0 };
    Texture2D securityConsole = { 0 };
    Texture2D vaultArtifact = { 0 };

    Vector2 dronePosition = { 0, 0 };

    int securityMode = 0;
    bool westRelay = false;
    bool archiveRelay = false;

    float hintTime = 0.0f;
    int hintCode = 0;

    bool finalArtifact = false;
    float escapeTimer = 55.0f;
    float cameraSweep = 0.0f;
    float alarmFlash = 0.0f;

    Shader shader = { 0 };

    int shaderLocation = -1;
    int screenSizeLocation = -1;

    Sound sounds[6] = {};

    Music music[3] = {};
    int currentMusic = -1;

    bool switchA = false;
    bool switchB = false;
    bool hasArtifact = false;
    bool distractionUsed = false;
    bool wasDetected = false;

    float alert = 0.0f;
    float previousTime = 0.0f;
    float accumulator = 0.0f;
    float cameraTime = 0.0f;
    float alarmCooldown = 0.0f;
    float investigationTime = 0.0f;

    int guardSteps[3] = { 1, 1, -1 };
    int guardPath[2] = { 0, 0 };

    GuardState guardState = PATROLLING;
};

extern GameData g;

const int SCREEN_WIDTH = 1280;
const int SCREEN_HEIGHT = 800;

const float FIXED_STEP = 1.0f / 60.0f;
const float PLAYER_SPEED = 175.0f;
const float GUARD_SPEED = 75.0f;

float distanceTo(Vector2 a, Vector2 b);
void drawTextAt(const char *message, int x, int y, int size, Color color);
void drawImageAt(Texture2D texture, int x, int y, float width, float height);
bool canMove(Vector2 position);
void playGameSound(int index);

#endif
