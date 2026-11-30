#pragma once
#include "Actor.h"
class Bullet : public Actor 
{

public:

	void Initialize();

	void Update();

	void Draw();

	bool GetFier() { return isFaier; }
	float GetRadius() { return bullet.radius; }
	Vector2 GetPos() { return bullet.pos; }

	void SetIsFier(bool fier) {  isFaier=fier;}

	void SetPos(Vector2 pos) { bullet.pos = pos; }

private:
	Actor::state bullet{};
	bool isFaier = false;
	bool isActive = false;
};
