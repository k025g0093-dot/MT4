#include "GameScene.h"
#include <Novice.h>
#include "Player.h"

void GameScene::Initialize() {

	player = new Player;
	player->Initialize();

};
void GameScene::Update() 
{

	player->Update();

};

void GameScene::Draw() {

	player->Draw();

}
