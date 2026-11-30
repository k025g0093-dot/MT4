#pragma once
struct Vector2
{
	float x;
	float y;
};
class Actor {
protected:
	struct state
	{
		Vector2 pos;
		float width;
		float height;
		float radius;
		int hp;
		int speed;
		bool isActive;
	};
};