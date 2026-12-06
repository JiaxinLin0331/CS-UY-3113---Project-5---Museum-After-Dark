#ifndef SCENE_H
#define SCENE_H

enum SceneType {
    MENU,
    INSTRUCTIONS,
    LEVEL1,
    LEVEL2_INTRO,
    LEVEL2,
    LEVEL3_INTRO,
    LEVEL3,
    GAME_OVER,
    LEVEL_COMPLETE
};

class Scene {
private:
    SceneType mType;

public:
    Scene(SceneType type) : mType(type) {}
    virtual ~Scene() {}

    SceneType getType() const { return mType; }

    virtual void handleInput() = 0;
    virtual void update(float dt) {}
    virtual void render() = 0;
};

class MenuScene : public Scene {
public:
    MenuScene() : Scene(MENU) {}

    void handleInput() override;
    void render() override;
};

class IntroScene : public Scene {
public:
    IntroScene(SceneType type) : Scene(type) {}

    void handleInput() override;
    void render() override;
};

class LevelScene : public Scene {
public:
    LevelScene(SceneType type) : Scene(type) {}

    void handleInput() override;
    void update(float dt) override;
    void render() override;
};

class ResultScene : public Scene {
public:
    ResultScene(SceneType type) : Scene(type) {}

    void handleInput() override;
    void render() override;
};

#endif
