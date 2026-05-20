#pragma once

#include <Windows.h>
#include <d3d11.h>
#include <wrl/client.h>

#include <chrono>

class Game
{
public:
	//ゲームの初期設定を行う
	void Initialize(HWND hwnd);


	//サイト等で調べたらExecuteで表現されているのですが、
	// 今回はunity等と同じupdateで表現
	void Update();

	void Render();
private:
	//DirectXの初期化
	void InitializeDirectX(HWND hwnd);

	//プレイヤーの頂点バッファ
	void CreatePlayerVertexBuffer();

	//プレイヤーの更新
	void UpdatePlayerVertexBuffer();

	//HLSLファイルを使ってシェーダーを作成
	void CreateShaders();

	//座標情報を定義をする？
	struct Vertex
	{
		float x;
		float y;
		float z;
	};

	//プレイヤーの位置情報の保持
	struct Player
	{
		float x;//中心のX座標
		float y;//中心のY座標
		float width;//横幅
		float height;//高さ
		float speed;//移動速度
	};

	Player player;

	
private:
	//DirectXの基本構成
	Microsoft::WRL::ComPtr<ID3D11Device> device;
	Microsoft::WRL::ComPtr<ID3D11DeviceContext> deviceContext;
	Microsoft::WRL::ComPtr<IDXGISwapChain> swapChain;
	Microsoft::WRL::ComPtr<ID3D11RenderTargetView> renderTargetView;

	//描画用のバッファを用意する
	Microsoft::WRL::ComPtr<ID3D11Buffer> vertexBuffer;

	//シェーダーを用意する
	Microsoft::WRL::ComPtr<ID3D11VertexShader> vertexShader;
	Microsoft::WRL::ComPtr<ID3D11PixelShader> pixelShader;
	Microsoft::WRL::ComPtr<ID3D11InputLayout> inputLayout;

	// タイマー用
	std::chrono::steady_clock::time_point lastTime;
};