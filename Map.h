#ifndef MAP_H
#define MAP_H

#include "raylib.h"

class Map {
private:
    bool mFloor[17][28];
    bool mWalls[17][28];
    bool mDoorA;
    bool mDoorB;
    bool mVaultGates[3];
    int mLevel;

    Texture2D mStone, mShadow, mWall, mClosed, mOpen;

    void room(int x1, int y1, int x2, int y2);

public:
    static const int WIDTH = 28, HEIGHT = 17, TILE = 42, LEFT = 52, TOP = 43;

    Map();
    void initialise();
    void setLevel(int level);

    void setDoorAOpen(bool open) { mDoorA = open; }
    void setDoorBOpen(bool open) { mDoorB = open; }
    void setVaultGate(int index, bool open);

    bool isBlocked(Rectangle box) const;
    bool isGallery(Vector2 point) const;
    bool blocksSight(Vector2 a, Vector2 b) const;

    void render(bool lightsOn) const;
    void shutdown();

    static Vector2 centre(int x, int y);
    static Rectangle tileRect(int x, int y);
};

#endif
