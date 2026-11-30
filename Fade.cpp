#include "Fade.h"
#include <algorithm>
#include<Novice.h>

void Fade::Initialize() {
	texture = Novice::LoadTexture("white1x1.png");
}

void Fade::Start(Status status, float duration) {

	mStatus = status;
	mDuration = duration;
	mCounter = 0.0f;

}

void Fade::Update() {

	switch (mStatus)
	{
	case Fade::Status::None:
		//何もしない
		break;
	case Fade::Status::FadeIn:
		mCounter += 1.0f / 60.0f;
		if (mCounter >= mDuration) {
			mCounter = mDuration;
		}
		color.a = std::clamp((mDuration - mCounter) / mDuration, 0.0f, 1.0f);
		color.a = color.a * 255.0f;

		break;
	case Fade::Status::FadeOut:
		mCounter += 1.0f / 60.0f;
		if (mCounter >= mDuration) {
			mCounter = mDuration;
		}
		color.a = std::clamp(mCounter / mDuration, 0.0f, 1.0f);
		color.a=color.a * 255.0f;

		break;
	default:
		break;
	}

}

void Fade::Draw() {

	if (mStatus == Status::None) {
		return;
	}
	int alpha = (int)color.a;
	Novice::DrawSprite(
		0, 0, 
		texture,
		1280, 720,
		0.0f,
		alpha);
}

bool  Fade::IsFinished() const {

	switch (mStatus)
	{
	case Fade::Status::None:
		break;
	case Fade::Status::FadeIn:
		if (mCounter >= mDuration) {
			return true;
		}
		else {
			return false;
		}
		break;
	case Fade::Status::FadeOut:
		if (mCounter >= mDuration) {
			return true;
		}
		else {

			return false;
		}
		break;
	default:
		break;
	}
	return true;
}
