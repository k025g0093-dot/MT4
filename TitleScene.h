#pragma once
#include "IScene.h"

class Fade;

class TitleScene : public IScene {

public:

	void Initialize()override;
	void Update()override;
	void Draw()override;

	bool IsFinished()const { return isFinished; }


private:
	//ゲームの状態
	bool isFinished = false;
	Fade* mFade = nullptr;
	Phese mPhese = Phese::kFadeIn;
	int texture = -1;

};
