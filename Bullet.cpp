#include "Bullet.h"
#include <Novice.h>
void Bullet::Initialize() {
	bullet.pos = {-1000, -1000};
	bullet.radius = 10;
	bullet.speed = 10;
}

void Bullet::Update() {

	if (isFaier) {
		isActive = true;
	}
	if (isActive) {
		bullet.pos.y -= bullet.speed;
		if (bullet.pos.y <0 -bullet.radius) {
			isActive = false;
			isFaier = false;
		}
	}
}

void Bullet::Draw() {
	Novice::DrawEllipse(
		(int)bullet.pos.x, 
		(int)bullet.pos.y, 
		(int)bullet.radius,
		(int)bullet.radius,
		0.0f, 0xFFFFFFFF,
		kFillModeSolid
	); 
}
