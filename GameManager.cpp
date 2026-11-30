#include "GameManager.h"

#include "TitleScene.h"
#include "GameScene.h"

// 初期化
void GameManager::Initialize() {


	scene = Scene::kTitle;

	title = new TitleScene();
	title->Initialize();
}

// シーン切り替え
void GameManager::ChangeScene() {
	switch (scene) {
	case Scene::kTitle:
		if (title->IsFinished()) {

			scene = Scene::kGame;

			delete title;
			title = nullptr;

			gameScene = new GameScene();
			gameScene->Initialize();
		}
		break;
	case Scene::kGame:
		if (gameScene->IsFinished()) {

			scene = Scene::kTitle;

			delete gameScene;
			gameScene = nullptr;

			title = new TitleScene();
			title->Initialize();
		}

		break;
	default:
		break;
	}
}

// ゲームの更新処理
void GameManager::UpdateScene() {
	switch (scene) {
	case Scene::kTitle:

		title->Update();

		break;
	case Scene::kGame:

		gameScene->Update();

		break;
	default:
		break;
	}
}

// ゲームの描画処理
void GameManager::DrawScene() {
	switch (scene) {
	case Scene::kTitle:

		title->Draw();
		break;
	case Scene::kGame:

		gameScene->Draw();
		break;
	default:
		break;
	}
}

GameManager::~GameManager() {

	delete title;
	title = nullptr;

	delete gameScene;
	gameScene = nullptr;
}