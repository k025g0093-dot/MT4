#include "Enemy.h"
#include <Novice.h>
void Enemy::Initialize() {
	enemy.pos = {100, 100};
	enemy.radius = 20;
	enemy.speed = 10;
	enemy.isActive = true;
}

void Enemy::Update() {

	if (enemy.pos.x < 0 + enemy.radius) {
		enemy.speed *= -1;
	}
	if (enemy.pos.x > 1280 - enemy.radius) {
		enemy.speed *= -1;
	}
	enemy.pos.x -= enemy.speed;
}

void Enemy::Draw() {
	if (!enemy.isActive) {
		return;
	}
	Novice::DrawEllipse((int)enemy.pos.x, (int)enemy.pos.y, (int)enemy.radius, (int)enemy.radius, 0.0f, 0xFFFFFFFF, kFillModeSolid);
}
