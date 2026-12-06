#ifndef ENTITY_H
#define ENTITY_H

#include "raylib.h"

enum Direction { DOWN, LEFT, UP, RIGHT };

class Entity {
private:
    Vector2 mPosition;
    Vector2 mMovement;
    float mSpeed;
    Direction mDirection;
    float mAnimationTime;
    int mFrame;
    Texture2D mTexture;

public:
    Entity();
    void initialise(const char *filepath, Vector2 position, float speed);
    void setMovement(Vector2 movement);
    void setPosition(Vector2 position);
    void setDirection(Direction direction);
    void update(float deltaTime);
    void render();
    void shutdown();

    Vector2 getPosition() const { return mPosition; }
    Vector2 getMovement() const { return mMovement; }
    Direction getDirection() const { return mDirection; }
};

#endif
