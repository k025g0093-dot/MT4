#include "GameScene.h"
#include "Enemy.h"
#include "Player.h"
#include <Novice.h>
#include <cmath>
void GameScene::Initialize() {

	player = new Player;
	player->Initialize();

	enemy = new Enemy;
	enemy->Initialize();
};
void GameScene::Update() {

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
};

void GameScene::Draw() {

	player->Draw();
	enemy->Draw();
}
