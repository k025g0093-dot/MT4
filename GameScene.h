#pragma once
#include "IScene.h"

class Player;
class Enemy;
class Fade;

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
	Fade* mFade = nullptr;
	Phese mPhese = Phese::kFadeIn;

	Player* player;
	Enemy* enemy;
};
