#pragma once
#include "IScene.h"

class Player;
class Enemy;

class GameScene :public IScene
{

public:

	void Initialize()override;
	void Update()override;
	void Draw()override;

	bool IsFinished()const { return isFinished; }

private:
	void Run();

	//ゲームの状態
	bool isFinished = false;

	Player* player;
	Enemy* enemy;
};
