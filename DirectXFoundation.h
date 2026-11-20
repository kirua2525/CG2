#pragma once
#include <d3d12.h>
#include <dxgi1_6.h>
#include <wrl.h>

class DirectXFoundation
{
public:

	void Initialize();

	void Update();

	void Draw();

public:

	void DeviceInitialize();

	void CommandInitialize();

private:

	//DirectX12デバイス
	Microsoft::WRL::ComPtr<ID3D12Device> device;

	//DXGIファクトリ
	Microsoft::WRL::ComPtr<IDXGIFactory7> dxgiFactory;


};

