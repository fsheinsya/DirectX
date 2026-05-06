#pragma once

#include <Windows.h>
#include <d3d11.h>
#include <wrl/client.h>

class Game
{
public:
	void Initialize(HWND hwnd);

	void Update();

	void Render();
private:
	//プレイヤーの情報の保持
	struct Player
	{
		float x;//中心のX座標
		float y;//中心のY座標
		float width;//横幅
		float height;//高さ
		float speed;//移動速度
	};

	Player player;

	//DirectXの初期化
	void InitializeDirectX(HWND hwnd);
private:
	//DIrectXの基本構成
	Microsoft::WRL::ComPtr<ID3D10Device> device;
	Microsoft::WRL::ComPtr<ID3D11DeviceContext> deviceContext;
	Microsoft::WRL::ComPtr<IDXGISwapChain> swapChain;
	Microsoft::WRL::ComPtr<ID3D11RenderTargetView> renderTargetView;
};