#include "GameScene.h"
#include "Enemy.h"
#include "Fade.h"
#include "Player.h"
#include <Novice.h>
#include <cmath>

void GameScene::Initialize() {

	player = new Player;
	player->Initialize();

	enemy = new Enemy;
	enemy->Initialize();

	mFade = new Fade();
	mFade->Initialize();
	mFade->Start(Fade::Status::FadeIn, 1.0f);
};
void GameScene::Update() {

	mFade->Update();

	switch (mPhese) {
	case Phese::kFadeIn:

		if (mFade->IsFinished()) {
			mPhese = Phese::kMain;
		}

		break;
	case Phese::kMain:
		Run();

		if (!enemy->IsActive()) {
			mFade->Start(Fade::Status::FadeOut, 1.0f);
			mPhese = Phese::kFadeOut;
		}

		break;
	case Phese::kFadeOut:

		if (mFade->IsFinished()) {
			isFinished = true;
		}

		break;
	default:
		break;
	}
};

void GameScene::Draw() {

	player->Draw();
	enemy->Draw();
}

void GameScene::Run() {
	player->Update();
	enemy->Update();

	if (enemy->IsActive()) {

		float widht = player->GetRadiusBullet() + enemy->GetRadius();

		float radiusX = player->GetBulletPos().x - enemy->GetPos().x;
		float radiusY = player->GetBulletPos().y - enemy->GetPos().y;

		float distance = sqrtf(radiusX * radiusX + radiusY * radiusY);

		if (distance <= widht) {

			enemy->SetIsAlive(false);
		}
	}
}