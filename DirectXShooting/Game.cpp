#include "Game.h"
#include <d3dcompiler.h>


//STL
#include <iostream>
#include <string>

#pragma comment(lib,"d3d11.lib")
#pragma comment(lib,"dxgi.lib")
#pragma comment(lib,"d3dcompiler.lib")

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

	lastTime = std::chrono::steady_clock::now();

	//GPUバッファの呼び出し
	CreatePlayerVertexBuffer();

	CreateShaders();
}

//プレイヤーの移動処理
void Game::Update()
{
	// 現在時刻を取得
	auto now = std::chrono::steady_clock::now();

	// 前フレームからの経過時間を秒単位で計算
	float deltaTime = std::chrono::duration<float>(now - lastTime).count();

	// 次フレームのために現在時刻を保存
	lastTime = now;

	//画面外に出ないようにするためにブレイヤーの半分の幅を求めている
	float halfWidth = player.width / 2.0f;

	//左キー入力
	if (GetAsyncKeyState(VK_LEFT) & 0x8000)
	{
		player.x -= player.speed * deltaTime;
	}

	//右キー入力
	if (GetAsyncKeyState(VK_RIGHT) & 0x8000)
	{
		player.x += player.speed * deltaTime;
	}

	//左端の画面外への制限
	if (player.x < halfWidth)
	{
		player.x = halfWidth;
	}

	//右端の画面外への制限
	if (player.x > 600.0f - halfWidth)
	{
		player.x = 600.0f - halfWidth;
	}

	UpdatePlayerVertexBuffer();
}

//ゲームの描画処理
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

	//ブレイヤーを描画をする
	UINT stride = sizeof(Vertex);

	UINT offset = 0;

	// C++側の Vertex と HLSL側の VSInput の対応表をセットする
	deviceContext->IASetInputLayout(inputLayout.Get());

	// 頂点バッファをセットする
	// 「この頂点データを使って描画してください」という命令
	deviceContext->IASetVertexBuffers(
		0,                       // スロット番号。今回は0
		1,                       // 頂点バッファの数。今回は1個
		vertexBuffer.GetAddressOf(),
		&stride,                 // 1頂点のサイズ
		&offset                  // 読み始め位置
	);

	//先刻の三角形を描画をする
	deviceContext->IASetPrimitiveTopology(
		D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST
	);

	deviceContext->VSSetShader(
		vertexShader.Get(),
		nullptr,
		0
	);

	//頂点シェーダーを用意する
	deviceContext->PSSetShader(
		pixelShader.Get(),
		nullptr,
		0
	);

	deviceContext->Draw(
		6,//頂点の数
		0//頂点の番号
	);


	//描画した結果を画面に ここで定義した情報をアプリに表示させる。
	//バックバッファをウィンドウに表示させる。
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

void Game::CreatePlayerVertexBuffer()
{
	//プレイヤーの座標計算
	float left = player.x - player.width / 2.0f;
	float right = player.x + player.width / 2.0f;
	float top = player.y - player.height / 2.0f;
	float bottom = player.y + player.height / 2.0f;

	//auto=型の推論
	//全体的な画面の座標を取得しているのかな？
	auto ConvertX = [](float x)
		{
			return (x / 600.0f) * 2.0f - 1.0f;
		};

	auto ConvertY = [](float y)
		{
			return 1.0f - (y / 800.0f) * 2.0f;
		};

	//2つの三角形を作って四角を作っている
	Vertex vertices[6] =
	{
		// 三角形1
		// 左上 → 右上 → 左下 の順にする
		{ ConvertX(left),  ConvertY(top),    0.0f }, // 左上
		{ ConvertX(right), ConvertY(top),    0.0f }, // 右上
		{ ConvertX(left),  ConvertY(bottom), 0.0f }, // 左下

		// 三角形2
		// 右上 → 右下 → 左下 の順にする
		{ ConvertX(right), ConvertY(top),    0.0f }, // 右上
		{ ConvertX(right), ConvertY(bottom), 0.0f }, // 右下
		{ ConvertX(left),  ConvertY(bottom), 0.0f }, // 左下
	};

	D3D11_BUFFER_DESC bufferDesc = {};

	//頂点を表示させる
	bufferDesc.ByteWidth = sizeof(Vertex) * 6;

	//GPUがよく使うバッファとして作る
	//DEFALUTからDYNAMICにする
	//固定値から変数にする7イメージ？
	bufferDesc.Usage = D3D11_USAGE_DYNAMIC;

	//頂点
	bufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;

	//CPUから直接書き換えない
	//=>書き換えるように変更
	bufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

	//特別なオプションは使わない（らしい）
	bufferDesc.MiscFlags = 0;

	//構造体バッファ（？）は使用しないらしいです
	bufferDesc.StructureByteStride = 0;

	//データを入れる場所を作る
	D3D11_SUBRESOURCE_DATA initData = {};

	initData.pSysMem = vertices;

	HRESULT hr = device->CreateBuffer(
		&bufferDesc,
		&initData,
		vertexBuffer.GetAddressOf()
	);
}

void Game::CreateShaders()
{
	Microsoft::WRL::ComPtr<ID3DBlob> vsBlob;
	Microsoft::WRL::ComPtr<ID3DBlob> errorBlob;

	Microsoft::WRL::ComPtr<ID3DBlob> psBlob;

	HRESULT hr = D3DCompileFromFile(
		L"PlayerShader.hlsl",     // 読み込むHLSLファイル
		nullptr,                  // マクロは使わない
		nullptr,                  // includeも特に使わない
		"VSMain",                 // HLSL内の頂点シェーダー関数名
		"vs_5_0",                 // 頂点シェーダーのバージョン
		0,                        // コンパイルオプション
		0,                        // エフェクトオプション
		vsBlob.GetAddressOf(),    // コンパイル成功時の結果
		errorBlob.GetAddressOf()  // エラー情報
	);

	if (FAILED(hr))
	{
		MessageBoxA(nullptr, "頂点シェーダーのコンパイルに失敗しました", "Error", MB_OK);
		return;
	}

	hr = device->CreateVertexShader(
		vsBlob->GetBufferPointer(), // コンパイル済みシェーダーの中身
		vsBlob->GetBufferSize(),    // コンパイル済みシェーダーのサイズ
		nullptr,
		vertexShader.GetAddressOf()
	);

	if (FAILED(hr))
	{
		MessageBoxA(nullptr, "頂点シェーダーの作成に失敗しました", "Error", MB_OK);
		return;
	}

	hr = D3DCompileFromFile(
		L"PlayerShader.hlsl",     // 読み込むHLSLファイル
		nullptr,
		nullptr,
		"PSMain",                 // HLSL内のピクセルシェーダー関数名
		"ps_5_0",                 // ピクセルシェーダーのバージョン
		0,
		0,
		psBlob.GetAddressOf(),
		errorBlob.GetAddressOf()
	);

	if (FAILED(hr))
	{
		MessageBoxA(nullptr, "ピクセルシェーダーのコンパイルに失敗しました", "Error", MB_OK);
		return;
	}

	hr = device->CreatePixelShader(
		psBlob->GetBufferPointer(),
		psBlob->GetBufferSize(),
		nullptr,
		pixelShader.GetAddressOf()
	);

	if (FAILED(hr))
	{
		MessageBoxA(nullptr, "ピクセルシェーダーの作成に失敗しました", "Error", MB_OK);
		return;
	}

	D3D11_INPUT_ELEMENT_DESC layout[] =
	{
		{
			"POSITION",              // HLSL側の semantic。float3 position : POSITION; と対応
			0,                       // POSITION0 の 0
			DXGI_FORMAT_R32G32B32_FLOAT, // float x, y, z の3つ
			0,                       // 入力スロット
			0,                       // Vertex構造体の先頭から読む
			D3D11_INPUT_PER_VERTEX_DATA, // 頂点ごとのデータ
			0
		}
	};

	hr = device->CreateInputLayout(
		layout,                    // 入力レイアウトの設定
		1,                         // 要素数。今回は POSITION だけなので1
		vsBlob->GetBufferPointer(),// 頂点シェーダーのコンパイル結果
		vsBlob->GetBufferSize(),
		inputLayout.GetAddressOf()
	);

	if (FAILED(hr))
	{
		MessageBoxA(nullptr, "InputLayoutの作成に失敗しました", "Error", MB_OK);
		return;
	}
}

//ゲームの更新処理に関するバッファ
void Game::UpdatePlayerVertexBuffer()
{
	// player.x, player.y は「四角形の中心座標」
	// width, height から四角形の端の座標を計算する
	float left = player.x - player.width / 2.0f;
	float right = player.x + player.width / 2.0f;
	float top = player.y - player.height / 2.0f;
	float bottom = player.y + player.height / 2.0f;

	auto ConvertX = [](float x)
		{
			return (x / 600.0f) * 2.0f - 1.0f;
		};

	auto ConvertY = [](float y)
		{
			return 1.0f - (y / 800.0f) * 2.0f;
		};

	Vertex vertices[6] =
	{
		// 三角形1
	   { ConvertX(left),  ConvertY(top),    0.0f }, // 左上
	   { ConvertX(right), ConvertY(top),    0.0f }, // 右上
	   { ConvertX(left),  ConvertY(bottom), 0.0f }, // 左下

	   // 三角形2
	   { ConvertX(right), ConvertY(top),    0.0f }, // 右上
	   { ConvertX(right), ConvertY(bottom), 0.0f }, // 右下
	   { ConvertX(left),  ConvertY(bottom), 0.0f }, // 左下
	};

	// GPU側の vertexBuffer をCPUから書き換えるための情報
	D3D11_MAPPED_SUBRESOURCE mappedResource = {};

	HRESULT hr = deviceContext->Map(
		vertexBuffer.Get(),
		0,
		D3D11_MAP_WRITE_DISCARD,
		0,
		&mappedResource
	);

	// Map に失敗した場合は、頂点バッファを書き換えられない
	if (FAILED(hr))
	{
		MessageBoxW(
			nullptr,
			L"頂点バッファの更新に失敗しました",
			L"Map Error",
			MB_OK
		);
		return;
	}

	memcpy(mappedResource.pData, vertices, sizeof(vertices));

	deviceContext->Unmap(vertexBuffer.Get(), 0);
}