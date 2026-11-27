#pragma once
class DirectXCommon
{
public:

	void directCommonInitialize();



private:

//DirectX12デバイス
	Microsoft::WRL::ComPtr<ID3D12Device> device;

	//DXGIファクトリ
	Microsoft::WRL::ComPtr<IDXGIFactory7> dxgiFactory;


};

