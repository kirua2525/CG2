#pragma once
#include "WindAPI.h"

#include <d3d12.h>
#include <dxgi1_6.h>
#include <wrl.h>

class DirectXFoundation
{
public:

	void Initialize(WindAPI* windAPI);

	void Update();

	void Draw();

public:

	void DeviceInitialize();

	void CommandInitialize();

	void SwapchainGenerate();

private:

	//DirectX12デバイス
	Microsoft::WRL::ComPtr<ID3D12Device> device;

	//DXGIファクトリ
	Microsoft::WRL::ComPtr<IDXGIFactory7> dxgiFactory;

	//WindowsAPI
	WindAPI* windAPI = nullptr;

};

