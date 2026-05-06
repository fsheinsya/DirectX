#include "Game.h"

#pragma comment(lib,"d3d11.lib")
#pragma comment(lib,"dxgi.lib")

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
	//背景色
	float clearColor[4] = {
		0.05f, //R
		0.05f, //G
		0.10f, //B
		1.0f //A
	};

	//色を塗りつぶす
	deviceContext->ClearRenderTargetView(
			renderTargetView.Get(),
			clearColor
			);

	//描画した結果を画面に
	swapChain->Present(1, 0);
}

void Game::InitializeDirectX(HWND hwnd)
{
	//スワップチェーンの設定　フレームの表示タイミングをきめているのかなあ
	DXGI_SWAP_CHAIN_DESC swapChainDesc = {};
	swapChainDesc.BufferCount = 1;
	swapChainDesc.BufferDesc.Width = 600;
	swapChainDesc.BufferDesc.Height = 800;
	swapChainDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	swapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	swapChainDesc.OutputWindow = hwnd;
	swapChainDesc.SampleDesc.Count = 1;
	swapChainDesc.Windowed = TRUE;

	// DirectXのデバイス、コンテキスト、スワップチェーンを作成する
	HRESULT hr = D3D11CreateDeviceAndSwapChain(
		nullptr,
		D3D_DRIVER_TYPE_HARDWARE,
		nullptr,
		0,
		nullptr,
		0,
		D3D11_SDK_VERSION,
		&swapChainDesc,
		swapChain.GetAddressOf(),
		device.GetAddressOf(),
		nullptr,
		deviceContext.GetAddressOf()
	);

	//hrの表記がミスった時の保険？
	if (FAILED(hr))
	{
		MessageBox(
			nullptr,
			L"DirectXの初期化に失敗しました。",
			L"Error",
			MB_OK
		);
		return;
	}

	//スワップチェーンからバックバッファを取得する
	//仮想的な画面を取得して描画を処理する
	Microsoft::WRL::ComPtr<ID3D11Texture2D> backBuffer;

	hr = swapChain->GetBuffer(
		0,
		__uuidof(ID3D11Texture2D),
		reinterpret_cast<void**>(backBuffer.GetAddressOf())
	);

	if (FAILED(hr))
	{
		MessageBox(
			nullptr,
			L"バックバッファの取得に失敗しました。",
			L"Error",
			MB_OK
		);
		return;
	}

	// バックバッファを描画先として使えるようにする
hr = device->CreateRenderTargetView(
    backBuffer.Get(),
    nullptr,
    renderTargetView.GetAddressOf()
);

if (FAILED(hr))
{
    MessageBox(
        nullptr,
        L"レンダーターゲットビューの作成に失敗しました。",
        L"Error",
        MB_OK
    );
    return;
}

	// 描画先を設定する
	deviceContext->OMSetRenderTargets(
		1,
		renderTargetView.GetAddressOf(),
		nullptr
	);

	// ビューポートを設定する
	D3D11_VIEWPORT viewport = {};
	viewport.TopLeftX = 0.0f;
	viewport.TopLeftY = 0.0f;
	viewport.Width = 600.0f;
	viewport.Height = 800.0f;
	viewport.MinDepth = 0.0f;
	viewport.MaxDepth = 1.0f;

	deviceContext->RSSetViewports(1, &viewport);

}