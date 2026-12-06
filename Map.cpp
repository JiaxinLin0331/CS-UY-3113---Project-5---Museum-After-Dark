#include "Map.h"
#include <cmath>

Map::Map() {
    mStone = { 0 };
    mShadow = { 0 };
    mWall = { 0 };
    mClosed = { 0 };
    mOpen = { 0 };

    mDoorA = false;
    mDoorB = false;
    mLevel = 1;

    for (int i = 0; i < 3; i++)
        mVaultGates[i] = false;

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            mFloor[y][x] = false;
            mWalls[y][x] = false;
        }
    }
}

Vector2 Map::centre(int x, int y) {
    return { LEFT + x * TILE + TILE / 2.0f, TOP + y * TILE + TILE / 2.0f };
}

Rectangle Map::tileRect(int x, int y) {
    return { (float)(LEFT + x * TILE), (float)(TOP + y * TILE), (float)TILE, (float)TILE };
}

void Map::room(int x1, int y1, int x2, int y2) {
    for (int y = y1; y <= y2; y++) {
        for (int x = x1; x <= x2; x++) {
            mFloor[y][x] = true;
        }
    }
}

void Map::initialise() {
    mStone = LoadTexture("floor_stone.png");
    mShadow = LoadTexture("floor_shadow.png");
    mWall = LoadTexture("wall_top.png");
    mClosed = LoadTexture("door_closed.png");
    mOpen = LoadTexture("door_open.png");

    setLevel(1);
}

void Map::setLevel(int level) {
    mLevel = level;
    mDoorA = false;
    mDoorB = false;

    for (int i = 0; i < 3; i++)
        mVaultGates[i] = false;

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            mFloor[y][x] = false;
            mWalls[y][x] = false;
        }
    }

    if (level == 1) {
        room(1, 7, 4, 10);
        room(5, 5, 9, 13);
        room(6, 2, 8, 4);
        room(11, 3, 20, 13);
        room(21, 7, 22, 11);
        room(23, 5, 26, 13);

        mFloor[8][10] = true;

        for (int y = 7; y <= 11; y++) {
            if (y != 9) mWalls[y][21] = true;
        }

        mWalls[4][15] = true;
        mWalls[5][15] = true;
        mWalls[10][15] = true;
        mWalls[11][15] = true;
    } else if (level == 2) {
        room(1, 8, 5, 12);
        room(5, 10, 9, 12);
        room(7, 3, 9, 12);

        room(7, 2, 12, 5);
        room(10, 5, 12, 9);

        room(10, 6, 23, 13);

        for (int y = 6; y <= 10; y++)
            mWalls[y][13] = true;

        for (int y = 9; y <= 13; y++)
            mWalls[y][16] = true;

        for (int y = 6; y <= 10; y++)
            mWalls[y][19] = true;

        for (int y = 9; y <= 13; y++)
            mWalls[y][21] = true;

        room(21, 2, 26, 5);
        room(22, 5, 23, 7);

        room(24, 8, 26, 12);

        for (int y = 8; y <= 12; y++) {
            if (y != 9) mWalls[y][23] = true;
        }
    } else if (level == 3) {
        room(1, 7, 6, 12);
        room(6, 8, 10, 11);
        room(9, 5, 12, 12);

        room(13, 5, 17, 12);
        room(18, 5, 22, 12);
        room(23, 4, 26, 11);

        for (int y = 5; y <= 12; y++) {
            if (y != 10) mWalls[y][12] = true;
        }

        for (int y = 5; y <= 12; y++) {
            if (y != 8) mWalls[y][17] = true;
        }

        for (int y = 5; y <= 12; y++) {
            if (y != 9) mWalls[y][22] = true;
        }

        mWalls[6][14] = true;
        mWalls[11][15] = true;
        mWalls[6][20] = true;
        mWalls[11][19] = true;
        mWalls[5][25] = true;
    }
}

void Map::setVaultGate(int index, bool open) {
    if (index >= 0 && index < 3)
        mVaultGates[index] = open;
}

bool Map::isGallery(Vector2 point) const {
    return point.x >= LEFT + 11 * TILE &&
           point.x < LEFT + 21 * TILE &&
           point.y >= TOP + 3 * TILE &&
           point.y < TOP + 14 * TILE;
}

bool Map::isBlocked(Rectangle box) const {
    int x1 = (int)floorf((box.x - LEFT) / TILE);
    int y1 = (int)floorf((box.y - TOP) / TILE);
    int x2 = (int)floorf((box.x + box.width - 0.01f - LEFT) / TILE);
    int y2 = (int)floorf((box.y + box.height - 0.01f - TOP) / TILE);

    for (int y = y1; y <= y2; y++) {
        for (int x = x1; x <= x2; x++) {
            if (x < 0 || y < 0 || x >= WIDTH || y >= HEIGHT)
                return true;

            if (!mFloor[y][x] || mWalls[y][x])
                return true;

            if (mLevel == 1 && x == 10 && y == 8 && !mDoorA)
                return true;

            if (mLevel == 1 && x == 21 && y == 9 && !mDoorB)
                return true;

            if (mLevel == 2 && x == 23 && y == 9 && !mDoorB)
                return true;

            if (mLevel == 3) {
                if (x == 12 && y == 10 && !mVaultGates[0])
                    return true;

                if (x == 17 && y == 8 && !mVaultGates[1])
                    return true;

                if (x == 22 && y == 9 && !mVaultGates[2])
                    return true;
            }
        }
    }

    return false;
}

void Map::render(bool lightsOn) const {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            Rectangle rectangle = tileRect(x, y);

            if (mFloor[y][x] && !mWalls[y][x]) {
                bool dark = ((mLevel == 1) &&
                    ((x >= 21 && x <= 22) ||
                    (x >= 11 && x <= 20 && !lightsOn))) ||
                    (mLevel == 3);

                Texture2D texture = dark ? mShadow : mStone;

                DrawTexturePro(texture, { 0, 0, (float)texture.width, (float)texture.height },
                               rectangle, { 0, 0 }, 0, WHITE);
            } else {
                bool adjacent = mWalls[y][x];

                if (x > 0 && mFloor[y][x - 1])
                    adjacent = true;

                if (x + 1 < WIDTH && mFloor[y][x + 1])
                    adjacent = true;

                if (y > 0 && mFloor[y - 1][x])
                    adjacent = true;

                if (y + 1 < HEIGHT && mFloor[y + 1][x])
                    adjacent = true;

                if (adjacent) {
                    DrawTexturePro(mWall, { 0, 0, (float)mWall.width, (float)mWall.height },
                                   rectangle, { 0, 0 }, 0, WHITE);
                }
            }
        }
    }

    if (mLevel == 1) {
        Texture2D doors[] = { mDoorA ? mOpen : mClosed, mDoorB ? mOpen : mClosed };

        int x[] = { 10, 21 };
        int y[] = { 8, 9 };

        for (int i = 0; i < 2; i++) {
            DrawTexturePro(doors[i], { 0, 0, (float)doors[i].width, (float)doors[i].height },
                           tileRect(x[i], y[i]), { 0, 0 }, 0, WHITE);
        }
    } else if (mLevel == 2) {
        Texture2D door = mDoorB ? mOpen : mClosed;

        DrawTexturePro(door, { 0, 0, (float)door.width, (float)door.height },
                       tileRect(23, 9), { 0, 0 }, 0, WHITE);
    } else if (mLevel == 3) {
        const int gx[3] = { 12, 17, 22 };
        const int gy[3] = { 10, 8, 9 };

        for (int i = 0; i < 3; i++) {
            Rectangle gate = tileRect(gx[i], gy[i]);
            Texture2D image = mVaultGates[i] ? mOpen : mClosed;

            DrawTexturePro(image, { 0, 0, (float)image.width, (float)image.height },
                           gate, { 0, 0 }, 0, WHITE);
        }
    }
}

bool Map::blocksSight(Vector2 a, Vector2 b) const {
    float dx = b.x - a.x;
    float dy = b.y - a.y;

    float length = sqrtf(dx * dx + dy * dy);
    int steps = (int)(length / 8.0f);

    if (steps < 2)
        return false;

    for (int i = 1; i < steps; i++) {
        float t = (float)i / (float)steps;
        Vector2 p = { a.x + dx * t, a.y + dy * t };
        Rectangle point = { p.x - 1, p.y - 1, 2, 2 };

        if (isBlocked(point))
            return true;
    }

    return false;
}

void Map::shutdown() {
    UnloadTexture(mStone);
    UnloadTexture(mShadow);
    UnloadTexture(mWall);
    UnloadTexture(mClosed);
    UnloadTexture(mOpen);
}
