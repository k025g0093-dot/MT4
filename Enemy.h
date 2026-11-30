#pragma once
#include "Actor.h"

class Enemy : public Actor {
public:
	void Initialize();

	void Update();

	void Draw();

	void SetIsAlive(bool isAlive) { enemy.isActive = isAlive; }
	bool IsActive() { return enemy.isActive; }

	float GetRadius() { return enemy.radius; }
	Vector2 GetPos() { return enemy.pos; }

private:
	Actor::state enemy{};
};
