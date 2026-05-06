#include "Game.h"

//ゲームの初期化
void Game::Initialize(HWND hwnd)
{
	InitializeDirectX(hwnd);

	//プレイヤーの初期位置とサイズを設定する
	player.x = 300.0f;
	player.y = 700.0f;
	player.width = 40.0f;
	player.height = 40.0f;
	player.speed = 300.0f;

	
}

//プレイヤーの移動処理
void Game::Update()
{

}

//描画処理
void Game::Render()
{
	//
}