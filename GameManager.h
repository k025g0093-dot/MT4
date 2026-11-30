#pragma once
#include <memory>

#include "IScene.h"

class TitleScene;
class GameScene;
class Clear;

class GameManager {

public:
	enum class Scene {
		kUnknown = 0,
		kTitle,
		kGame,
		kGameClear,
		kGameOver
	};

public:

	void Initialize();

	void ChangeScene();
	void UpdateScene();
	void DrawScene();

	~GameManager();

private:
	TitleScene* title = nullptr;
	GameScene* gameScene = nullptr;
	Clear* clear = nullptr;

	Scene scene = Scene::kTitle;

};
