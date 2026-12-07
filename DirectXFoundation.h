#pragma once
#include "WindAPI.h"

#include <array>
#include <cstdint>
#include <d3d12.h>
#include <dxgi1_6.h>
#include <dxcapi.h>
#include <wrl.h>
#include <string>
#include <format>
#include <chrono>

class DirectXFoundation
{
public:

	void Initialize(WindAPI* windAPI);

	void Update();

	void Draw();

	void PreDraw();

	void PostDraw();

public:

	//デバイスの初期化関数
	void DeviceInitialize();

	//コマンドの初期化関数
	void CommandInitialize();

	//スワップチェーンの生成関数
	void SwapchainGenerate();

	//深度バッファの生成関数
	void DepthbufferGenerating();

	void DescriptorHpGenerating();

	//レンダ‐ターゲットビューの初期化関数
	void RTVInitialize();

	//深度ステンシルビューの初期化関数
	void DepthStencilViewInitialize();

	//フェンスの初期化関数
	void FenceInitialize();

	//ビューポート矩形の初期化関数
	void ViewPortInitialize();

	//シザリング矩形の初期化関数
	void ScissorRectInitialize();

	//DXcコンパイラの生成関数
	void DxcCompilerInitialize();

	//ImGUiの初期化関数
	void ImGuiInitialize();

public:

	//SRVに特化した公開用の関数
	//SRVCPU
	D3D12_CPU_DESCRIPTOR_HANDLE GetSRVCPUDescriptorHandle(uint32_t index);

	//SRVGPU
	D3D12_GPU_DESCRIPTOR_HANDLE GetSRVGPUDescriptorHandle(uint32_t index);

	//スワップチェーンリソース
	std::array<Microsoft::WRL::ComPtr<ID3D12Resource>, 2> swapChainResources;

	//getter
	ID3D12Device* GetDevice() const { return device.Get(); }
	D3D12GraphicsCommandList* GetCommandList() const { return commandList.Get(); }

	//シェダーコンパイル
	Microsoft::WRL::ComPtr<IDxcBlob> CompileShader(
		const std::wstring& filePath,
		const wchar_t* profile
	);

private:

	//DirectX12デバイス
	Microsoft::WRL::ComPtr<ID3D12Device> device;

	//DXGIファクトリ
	Microsoft::WRL::ComPtr<IDXGIFactory7> dxgiFactory;

	//WindowsAPI
	WindAPI* windAPI = nullptr;

	// コマンド関連
	Microsoft::WRL::ComPtr<ID3D12CommandQueue> commandQueue;
	Microsoft::WRL::ComPtr<ID3D12CommandAllocator> commandAllocator;
	Microsoft::WRL::ComPtr<ID3D12GraphicsCommandList> commandList;

	// スワップチェーン
	Microsoft::WRL::ComPtr<IDXGISwapChain4> swapChain;

	// 深度バッファ
	Microsoft::WRL::ComPtr<ID3D12Resource> depthStencilResource;

	// デスクリプタヒープ・サイズ
	Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> rtvDescriptorHeap;
	Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> dsvDescriptorHeap;
	Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> srvDescriptorHeap;
	uint32_t desriptorSizeSRV = 0;
	uint32_t desriptorSizeRTV = 0;
	uint32_t desriptorSizeDSV = 0;

	// RTVハンドル
	std::array<D3D12_CPU_DESCRIPTOR_HANDLE, 2> rtvHandles;

	// フェンス
	Microsoft::WRL::ComPtr<ID3D12Fence> fence;
	uint64_t fenceValue = 0;
	HANDLE fenceEvent = nullptr;

	// ビューポート・シザー矩形
	D3D12_VIEWPORT viewport{};
	D3D12_RECT scissorRect{};

	// DXCコンパイラ
	Microsoft::WRL::ComPtr<IDxcUtils> dxcUtils;
	Microsoft::WRL::ComPtr<IDxcCompiler3> dxcCompiler;

	//深度バッファの生成関数
	Microsoft::WRL::ComPtr<ID3D12Resource> CreateDepthStencilTextureResource(Microsoft::WRL::ComPtr<ID3D12Device> device, int32_t width, int32_t height);

	//デスクリプタヒープ生成関数
	Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> CreateDescriptorHeap(D3D12_DESCRIPTOR_HEAP_TYPE heapType, UINT numDescriptors, bool shaderVisible);

	//デスクリプタハンドル取得関数
	D3D12_CPU_DESCRIPTOR_HANDLE GetCPUDescriptorHandle(Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> descriptorHeap, uint32_t descriptorSize, uint32_t index);

	D3D12_GPU_DESCRIPTOR_HANDLE GetGPUDescriptorHandle(Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> descriptorHeap, uint32_t descriptorSize, uint32_t index);
	
	//フェンス値
	UINT64 fenceVal = 0;

	//バッファリソースの生成
	Microsoft::WRL::ComPtr<ID3D12Resource> CreateBufferResource(size_t sizeInBytes);

	//テクスチャリソースの生成
	Microsoft::WRL::ComPtr<ID3D12Resource> CreateTextureResource(const DirectX::TexMetadata& metadata);

	//テクスチャデータの転送
	void UploadTextureData(Microsoft::WRL::ComPtr<ID3D12Resource> texture, const DirectX::ScratchImage& mipImages);

	//テクスチャファイルの読み込み
	static DirectX::ScratchImage LoadTexture(const std::string& filePath);

	//FPS固定初期化
	void InitializeFixFPS();

	//FPS固定更新
	void UpdateFixFPS();

	//記録時間(FPS固定用)
	std::chrono::steady_clock::time_point reference_;

	Microsoft::WRL::ComPtr<IDxcIncludeHandler> includeHandler;

};

