#include "Entity.h"
#include <cmath>

Entity::Entity() {
    mPosition = { 0.0f, 0.0f };
    mMovement = { 0.0f, 0.0f };
    mSpeed = 0.0f;
    mDirection = DOWN;
    mAnimationTime = 0.0f;
    mFrame = 0;
    mTexture = { 0 };
}

void Entity::initialise(const char *filepath, Vector2 position, float speed) {
    mTexture = LoadTexture(filepath);
    mPosition = position;
    mSpeed = speed;
}

void Entity::setMovement(Vector2 movement) {
    mMovement = movement;
    if (mMovement.x > 0.0f) mDirection = RIGHT;
    else if (mMovement.x < 0.0f) mDirection = LEFT;
    else if (mMovement.y > 0.0f) mDirection = DOWN;
    else if (mMovement.y < 0.0f) mDirection = UP;
}

void Entity::setPosition(Vector2 position) {
    mPosition = position;
}

void Entity::setDirection(Direction direction) {
    mDirection = direction;
}

void Entity::update(float deltaTime) {
    float length = sqrtf(mMovement.x * mMovement.x + mMovement.y * mMovement.y);
    if (length > 1.0f) {
        mMovement.x /= length;
        mMovement.y /= length;
    }

    mPosition.x += mMovement.x * mSpeed * deltaTime;
    mPosition.y += mMovement.y * mSpeed * deltaTime;

    if (length > 0.0f) {
        mAnimationTime += deltaTime;
        if (mAnimationTime >= 0.14f) {
            mFrame = (mFrame + 1) % 4;
            mAnimationTime = 0.0f;
        }
    } else {
        mFrame = 0;
    }
}

void Entity::render() {
    Rectangle source = { mFrame * 96.0f, static_cast<float>(mDirection) * 96.0f, 96.0f, 96.0f };
    Rectangle destination = { mPosition.x - 21.0f, mPosition.y - 29.0f, 42.0f, 42.0f };
    DrawTexturePro(mTexture, source, destination, { 0.0f, 0.0f }, 0.0f, WHITE);
}

void Entity::shutdown() {
    UnloadTexture(mTexture);
}
