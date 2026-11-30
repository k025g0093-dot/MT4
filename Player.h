#pragma once
#include "Actor.h"
#include "Bullet.h"

class Player:public Actor
{
public:

	void Initialize();

	void Update();

	void Draw();

	float GetRadiusBullet() { return bullet->GetRadius(); }
	Vector2 GetBulletPos() { return bullet->GetPos(); }

private:

	Actor::state player{};
	Bullet* bullet = nullptr;
};

