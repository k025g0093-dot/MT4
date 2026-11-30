#include "GameManager.h"

#include "Clear.h"
#include "GameScene.h"
#include "TitleScene.h"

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

			scene = Scene::kGameClear;

			delete gameScene;
			gameScene = nullptr;

			clear = new Clear();
			clear->Initialize();
		}
		break;

	case Scene::kGameClear:
		if (clear->IsFinished()) {

			scene = Scene::kTitle;

			delete clear;
			clear = nullptr;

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
	case Scene::kGameClear:
		clear->Update();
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

	case Scene::kGameClear:
		clear->Draw();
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

	delete clear;
	clear = nullptr;
}