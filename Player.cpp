#include "Player.h"
#include <Novice.h>
void Player::Initialize() {
	player.pos = {400, 400};
	player.radius = 20;
	player.speed = 10;

	bullet = new Bullet();
	bullet->Initialize();
}

void Player::Update() {

	if (Novice::CheckHitKey(DIK_W)) {
		if (player.pos.y < 0 + player.radius) {
			return;
		}
		player.pos.y -= player.speed;
	}
	if (Novice::CheckHitKey(DIK_S)) {
		if (player.pos.y > 720 - player.radius) {
			return;
		}
		player.pos.y += player.speed;
	}
	if (Novice::CheckHitKey(DIK_A)) {
		if (player.pos.x < 0 + player.radius) {
			return;
		}
		player.pos.x -= player.speed;
	}
	if (Novice::CheckHitKey(DIK_D)) {
		if (player.pos.x > 1280 - player.radius) {
			return;
		}
		player.pos.x += player.speed;
	}

	if (!bullet->GetFier()) {
		if (Novice::CheckHitKey(DIK_SPACE)) {
			bullet->SetIsFier(true);
			bullet->SetPos(player.pos);
		}
	}
	bullet->Update();
}

void Player::Draw() {

	Novice::DrawEllipse((int)player.pos.x, (int)player.pos.y, (int)player.radius, (int)player.radius, 0.0f, 0xFFFFFFFF, kFillModeSolid);

	bullet->Draw();
}
