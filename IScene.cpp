#include "IScene.h"

int IScene::sceneNo = TITLE;

IScene::~IScene() {}

int IScene::GetSecene() { return sceneNo; }