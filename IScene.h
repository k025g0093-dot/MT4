#pragma once
enum SCENE { TITLE, GAMESCENE, CLEAR };

class IScene {

protected:
	// シーンの番号
	static int sceneNo;

public:
	virtual void Init() = 0;
	virtual void Update() = 0;
	virtual void Draw() = 0;

	virtual ~IScene();

	int GetSecene();
};
