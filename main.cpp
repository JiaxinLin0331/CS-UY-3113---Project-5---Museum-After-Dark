/**

* Author: Jiaxin Lin

* Assignment: Museum After Dark

* Date due: 12/07/2026, 2:00pm

* I pledge that I have completed this assignment without

* collaborating with anyone else, in conformance with the

* NYU School of Engineering Policies and Procedures on

* Academic Misconduct.

**/

#include "raylib.h"
#include "GameData.h"
#include "GuardAI.h"
#include "Level1.h"
#include "Level2.h"
#include "Level3.h"
#include <cmath>

GameData g;

float distanceTo(Vector2 a, Vector2 b) {
    float dx = a.x - b.x;
    float dy = a.y - b.y;

    return sqrtf(dx * dx + dy * dy);
}

void drawTextAt(const char *message, int x, int y, int size, Color color) {
    DrawText(message, x, y, size, color);
}

void drawImageAt(Texture2D texture, int x, int y, float width, float height) {
    Vector2 p = Map::centre(x, y);

    DrawTexturePro(texture,
        { 0, 0, (float)texture.width, (float)texture.height },
        { p.x - width / 2, p.y - height / 2, width, height },
        { 0, 0 }, 0, WHITE);
}

void playGameSound(int index) {
    if (IsSoundPlaying(g.sounds[index]))
        StopSound(g.sounds[index]);

    PlaySound(g.sounds[index]);
}

bool canMove(Vector2 p) {
    Rectangle box = { p.x - 12, p.y - 10, 24, 20 };

    if (g.map.isBlocked(box))
        return false;

    if (g.scene == LEVEL1)
        return !blockedByLevel1Props(box);

    if (g.scene == LEVEL2)
        return !blockedByLevel2Props(box);

    return !blockedByLevel3Props(box);
}

void resetLevel(int level) {
    if (g.currentMusic >= 0)
        StopMusicStream(g.music[g.currentMusic]);

    g.currentMusic = -1;
    StopSound(g.sounds[5]);

    g.scene = level == 1 ? LEVEL1 : level == 2 ? LEVEL2 : LEVEL3;
    g.retryScene = g.scene;

    g.map.setLevel(level);
    g.player.setPosition(Map::centre(2, 9));
    g.player.setMovement({ 0, 0 });

    g.alert = 0;
    g.wasDetected = false;
    g.accumulator = 0;

    resetGuards(level);

    if (level == 1)
        resetLevel1();
    else if (level == 2)
        resetLevel2();
    else
        resetLevel3();
}

void initialise() {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Museum After Dark");
    SetTargetFPS(60);
    InitAudioDevice();

    const char *soundFiles[] = {
        "switch.wav", "pickup.wav", "alert.wav",
        "win.wav", "lose.wav", "alarm.wav"
    };

    float soundVolumes[6] = { 0.80f, 0.85f, 0.90f, 0.90f, 0.90f, 0.60f };

    for (int i = 0; i < 6; i++) {
        g.sounds[i] = LoadSound(soundFiles[i]);
        SetSoundVolume(g.sounds[i], soundVolumes[i]);
    }

    const char *musicFiles[] = { "level1.ogg", "level2.ogg", "level3.ogg" };

    for (int i = 0; i < 3; i++) {
        g.music[i] = LoadMusicStream(musicFiles[i]);
        g.music[i].looping = true;
        SetMusicVolume(g.music[i], 0.35f);
    }

    g.map.initialise();
    g.player.initialise("player_walk_4dir.png", Map::centre(2, 9), PLAYER_SPEED);

    for (int i = 0; i < 3; i++) {
        g.guards[i].initialise("guard_walk_4dir.png", Map::centre(13 + i, 7), GUARD_SPEED);
    }

    g.display = LoadTexture("display_case.png");
    g.desk = LoadTexture("reception_desk.png");
    g.plant = LoadTexture("plant.png");
    g.statue = LoadTexture("statue.png");
    g.artifact = LoadTexture("artifact.png");
    g.switchOn = LoadTexture("switch_on.png");
    g.switchOff = LoadTexture("switch_off.png");
    g.doorClosed = LoadTexture("door_closed.png");
    g.doorOpen = LoadTexture("door_open.png");
    g.painting = LoadTexture("painting_landscape.png");
    g.alarmConsole = LoadTexture("alarm_console.png");
    g.alarmSiren = LoadTexture("alarm_siren.png");
    g.securityCamera = LoadTexture("security_camera.png");
    g.securityDrone = LoadTexture("security_drone.png");
    g.securityConsole = LoadTexture("security_console.png");
    g.vaultArtifact = LoadTexture("vault_artifact.png");

    g.shader = LoadShader(0, "alert.fs");
    g.shaderLocation = GetShaderLocation(g.shader, "alertLevel");
    g.screenSizeLocation = GetShaderLocation(g.shader, "screenSize");

    resetLevel(1);

    g.scene = MENU;
    g.previousTime = (float)GetTime();
}

void updateMusic() {
    int nextMusic = -1;

    if (g.scene == LEVEL1)
        nextMusic = 0;
    else if (g.scene == LEVEL2)
        nextMusic = 1;
    else if (g.scene == LEVEL3)
        nextMusic = 2;

    if (g.scene != LEVEL2) {
        if (IsSoundPlaying(g.sounds[5]))
            StopSound(g.sounds[5]);
    }

    if (nextMusic != g.currentMusic) {
        if (g.currentMusic >= 0)
            StopMusicStream(g.music[g.currentMusic]);

        g.currentMusic = nextMusic;

        if (g.currentMusic >= 0)
            PlayMusicStream(g.music[g.currentMusic]);
    }

    if (g.currentMusic >= 0)
        UpdateMusicStream(g.music[g.currentMusic]);
}

Scene *getScene() {
    static MenuScene menu;
    static IntroScene instructions(INSTRUCTIONS);
    static IntroScene intro2(LEVEL2_INTRO);
    static IntroScene intro3(LEVEL3_INTRO);

    static LevelScene level1(LEVEL1);
    static LevelScene level2(LEVEL2);
    static LevelScene level3(LEVEL3);

    static ResultScene gameOver(GAME_OVER);
    static ResultScene complete(LEVEL_COMPLETE);

    switch (g.scene) {
        case MENU:
            return &menu;
        case INSTRUCTIONS:
            return &instructions;
        case LEVEL1:
            return &level1;
        case LEVEL2_INTRO:
            return &intro2;
        case LEVEL2:
            return &level2;
        case LEVEL3_INTRO:
            return &intro3;
        case LEVEL3:
            return &level3;
        case GAME_OVER:
            return &gameOver;
        case LEVEL_COMPLETE:
            return &complete;
    }

    return &menu;
}

void MenuScene::handleInput() {
    if (IsKeyPressed(KEY_ENTER))
        g.scene = INSTRUCTIONS;
}

void MenuScene::render() {
    drawTextAt("Museum After Dark", 385, 315, 48, WHITE);
    drawTextAt("Press Enter to Start", 510, 460, 24, WHITE);
}

void IntroScene::handleInput() {
    if (!IsKeyPressed(KEY_ENTER))
        return;

    if (getType() == INSTRUCTIONS)
        resetLevel(1);
    else if (getType() == LEVEL2_INTRO)
        resetLevel(2);
    else if (getType() == LEVEL3_INTRO)
        resetLevel(3);
}

void IntroScene::render() {
    if (getType() == INSTRUCTIONS) {
        drawTextAt("LEVEL 1 - LIGHTS OUT", 400, 165, 38, WHITE);
        drawTextAt("Sneak into the museum and steal the artifact.", 345, 280, 23, LIGHTGRAY);
        drawTextAt("WASD - Move", 535, 375, 23, WHITE);
        drawTextAt("E - Interact with objects", 480, 430, 23, WHITE);
        drawTextAt("Use light switches to avoid detection.", 400, 485, 23, YELLOW);
    } else if (getType() == LEVEL2_INTRO) {
        drawTextAt("LEVEL 2 - THE DISTRACTION", 320, 165, 38, WHITE);
        drawTextAt("The vault is heavily guarded.", 465, 280, 23, LIGHTGRAY);
        drawTextAt("Find the control room.", 495, 375, 23, WHITE);
        drawTextAt("Use a fake alarm to distract the guards.", 380, 430, 23, WHITE);
        drawTextAt("Reach the exit while they're away.", 435, 485, 23, YELLOW);
    } else if (getType() == LEVEL3_INTRO) {
        drawTextAt("LEVEL 3 - GHOST PROTOCOL", 305, 165, 38, WHITE);
        drawTextAt("The final vault is protected by cameras.", 365, 280, 23, LIGHTGRAY);
        drawTextAt("Reroute cameras using control consoles.", 380, 375, 23, WHITE);
        drawTextAt("Activate relays to unlock the vault.", 415, 430, 23, WHITE);
        drawTextAt("Avoid the drone's spotlight.", 475, 485, 23, YELLOW);
    }

    drawTextAt("Press Enter to Begin", 510, 690, 25, GREEN);
}

void LevelScene::handleInput() {
    if (IsKeyPressed(KEY_R)) {
        resetLevel(getType() == LEVEL1 ? 1 : getType() == LEVEL2 ? 2 : 3);
        return;
    }

    Vector2 movement = { 0, 0 };

    if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))
        movement.y--;

    if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))
        movement.y++;

    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))
        movement.x--;

    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT))
        movement.x++;

    g.player.setMovement(movement);

    if (IsKeyPressed(KEY_E)) {
        if (getType() == LEVEL1)
            interactLevel1();
        else if (getType() == LEVEL2)
            interactLevel2();
        else
            interactLevel3();
    }
}

void ResultScene::handleInput() {
    if (IsKeyPressed(KEY_R)) {
        resetLevel(g.retryScene == LEVEL1 ? 1 : g.retryScene == LEVEL2 ? 2 : 3);
    } else if (IsKeyPressed(KEY_ENTER)) {
        g.scene = MENU;
    }
}

void processInput() {
    getScene()->handleInput();
}

void updateLevel(float dt) {
    Vector2 previous = g.player.getPosition();
    g.player.update(dt);
    Vector2 current = g.player.getPosition();

    if (!canMove(current)) {
        Vector2 horizontal = { current.x, previous.y };
        Vector2 vertical = { previous.x, current.y };

        if (canMove(horizontal))
            g.player.setPosition(horizontal);
        else if (canMove(vertical))
            g.player.setPosition(vertical);
        else
            g.player.setPosition(previous);
    }

    if (g.scene != LEVEL3)
        updateGuards(dt);

    if (g.scene == LEVEL1)
        updateLevel1(dt);
    else if (g.scene == LEVEL2)
        updateLevel2(dt);
    else
        updateLevel3(dt);

    if (g.scene != LEVEL1 && g.scene != LEVEL2 && g.scene != LEVEL3)
        return;

    bool detected = false;
    Vector2 p = g.player.getPosition();

    int count = g.scene == LEVEL1 ? 2 : g.scene == LEVEL2 ? 3 : 0;

    for (int i = 0; i < count; i++) {
        Vector2 guard = g.guards[i].getPosition();

        bool visible = g.scene == LEVEL2 ||
            (g.switchA && !g.switchB && g.map.isGallery(p));

        if (visible && guardSeesPlayer(i, p))
            detected = true;

        if (distanceTo(guard, p) < 25)
            detected = true;
    }

    if (g.scene == LEVEL1) {
        Vector2 direction = ((int)(g.cameraTime / 2.0f) % 2 == 0)
            ? Vector2{ 0, 1 } : Vector2{ 1, 0 };

        if (insideVision(Map::centre(22, 8), direction, p, 108) &&
            !g.map.blocksSight(Map::centre(22, 8), p)) {
            detected = true;
        }
    }

    if (g.scene == LEVEL3 && level3Detected())
        detected = true;

    if (detected && !g.wasDetected)
        playGameSound(2);

    g.wasDetected = detected;

    if (detected)
        g.alert += 45.0f * dt;
    else
        g.alert -= 16.0f * dt;

    if (g.alert < 0)
        g.alert = 0;

    if (g.alert >= 100) {
        g.alert = 100;
        g.retryScene = g.scene;
        g.scene = GAME_OVER;

        StopSound(g.sounds[5]);
        playGameSound(4);
    }
}

void LevelScene::update(float dt) {
    updateLevel(dt);
}

void update() {
    float now = (float)GetTime();
    float dt = now - g.previousTime;
    g.previousTime = now;

    if (dt > 0.05f)
        dt = 0.05f;

    if (g.scene != LEVEL1 && g.scene != LEVEL2 && g.scene != LEVEL3) {
        g.accumulator = 0;
        return;
    }

    g.accumulator += dt;

    while (g.accumulator >= FIXED_STEP) {
        getScene()->update(FIXED_STEP);
        g.accumulator -= FIXED_STEP;

        if (g.scene != LEVEL1 && g.scene != LEVEL2 && g.scene != LEVEL3)
            break;
    }
}

void drawLevelScreen() {
    bool level1 = (g.scene == LEVEL1 ||
        ((g.scene == GAME_OVER || g.scene == LEVEL_COMPLETE) && g.retryScene == LEVEL1));

    bool level3 = (g.scene == LEVEL3 ||
        ((g.scene == GAME_OVER || g.scene == LEVEL_COMPLETE) && g.retryScene == LEVEL3));

    if (level1)
        renderLevel1();
    else if (level3)
        renderLevel3();
    else
        renderLevel2();

    DrawRectangle(0, 0, SCREEN_WIDTH, 38, { 16, 20, 32, 255 });

    drawTextAt(
        level1 ? "LEVEL 1 - MUSEUM" :
        level3 ? "LEVEL 3 - GHOST PROTOCOL" :
                 "LEVEL 2 - THE DISTRACTION", 24, 9, 20, WHITE);

    drawTextAt("ALERT", 970, 9, 18, WHITE);
    DrawRectangle(1040, 12, 200, 17, DARKGRAY);
    DrawRectangle(1040, 12, (int)(g.alert * 2), 17, RED);

    DrawRectangle(0, 767, SCREEN_WIDTH, 33, { 16, 20, 32, 255 });

    const char *objective = "FIND SWITCH A";

    if (level1) {
        if (g.switchA)
            objective = "REACH SWITCH B";

        if (g.switchB)
            objective = "TAKE THE ARTIFACT";

        if (g.hasArtifact)
            objective = "REACH THE EXIT";
    } else if (level3) {
        objective = !g.finalArtifact ?
            "REROUTE CAMERAS / ACTIVATE RELAYS" :
            "RETURN TO THE GREEN EXIT";
    } else {
        objective = !g.distractionUsed ?
            "REACH THE CONTROL ROOM" :
            (g.guardState != PATROLLING ?
             "REACH EXIT IN VAULT STAIRS" :
             "TRIGGER THE ALARM AGAIN");
    }

    drawTextAt(objective, 24, 774, 17, WHITE);
    drawTextAt("WASD: MOVE   E: INTERACT   R: RESTART", 690, 774, 16, WHITE);

    if (g.scene == GAME_OVER || g.scene == LEVEL_COMPLETE) {
        DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, { 0, 0, 0, 185 });

        drawTextAt(g.scene == GAME_OVER ? "Game Over" : "The Heist Complete!",
            390, 305, 40, g.scene == GAME_OVER ? RED : GREEN);

        drawTextAt("R: Retry       Enter: Menu", 450, 450, 22, WHITE);
    }

    if (g.shader.id != 0 && g.shaderLocation >= 0 &&
        g.screenSizeLocation >= 0 && g.alert > 50.0f) {
        float value = g.alert / 100.0f;
        float screenSize[2] = { (float)GetRenderWidth(), (float)GetRenderHeight() };

        SetShaderValue(g.shader, g.shaderLocation, &value, SHADER_UNIFORM_FLOAT);
        SetShaderValue(g.shader, g.screenSizeLocation, screenSize, SHADER_UNIFORM_VEC2);

        BeginShaderMode(g.shader);
        DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, WHITE);
        EndShaderMode();
    }
}

void LevelScene::render() {
    drawLevelScreen();
}

void ResultScene::render() {
    drawLevelScreen();
}

void render() {
    BeginDrawing();
    ClearBackground({ 16, 14, 28, 255 });
    getScene()->render();
    EndDrawing();
}

void shutdown() {
    if (g.currentMusic >= 0)
        StopMusicStream(g.music[g.currentMusic]);

    for (int i = 0; i < 3; i++) {
        UnloadMusicStream(g.music[i]);
    }

    for (int i = 0; i < 6; i++) {
        UnloadSound(g.sounds[i]);
    }

    g.player.shutdown();

    for (int i = 0; i < 3; i++)
        g.guards[i].shutdown();

    g.map.shutdown();

    Texture2D *textures[] = {
        &g.display, &g.desk, &g.plant, &g.statue,
        &g.artifact, &g.switchOn, &g.switchOff,
        &g.doorClosed, &g.doorOpen, &g.painting,
        &g.alarmConsole, &g.alarmSiren,
        &g.securityCamera, &g.securityDrone,
        &g.securityConsole, &g.vaultArtifact
    };

    for (int i = 0; i < 16; i++) {
        UnloadTexture(*textures[i]);
    }

    if (g.shader.id)
        UnloadShader(g.shader);

    CloseAudioDevice();
    CloseWindow();
}

int main() {
    initialise();

    while (!WindowShouldClose()) {
        processInput();
        update();
        updateMusic();
        render();
    }

    shutdown();

    return 0;
}
