#pragma once
enum SCENE { TITLE, GAMESCENE, CLEAR };

enum class Phese {
	kFadeIn,
	kMain,
	kDeht,
	kClear,
	kFadeOut,
};

class IScene {

protected:
	// シーンの番号
	static int sceneNo;

public:
	virtual void Initialize() = 0;
	virtual void Update() = 0;
	virtual void Draw() = 0;

	virtual ~IScene();

	int GetScene();
};
