#include "Clear.h"
#include "Fade.h"
#include <Novice.h>
void Clear::Initialize() {

	mFade = new Fade();
	mFade->Initialize();
	mFade->Start(Fade::Status::FadeIn, 1.0f);
};
void Clear::Update() {

	mFade->Update();

	switch (mPhese)
	{
	case Phese::kFadeIn:

		if (mFade->IsFinished()) {
			mPhese = Phese::kMain;
		}

		break;
	case Phese::kMain:

		if (Novice::CheckHitKey(DIK_SPACE)) {
			mFade->Start(Fade::Status::FadeOut, 1.0f);
			mPhese = Phese::kFadeOut;
		}

		break;
	case Phese::kFadeOut:

		if (mFade->IsFinished()) {
			isFinished = true;
		}

		break;
	default:
		break;
	}

};

void Clear::Draw() {
	mFade->Draw();
}
