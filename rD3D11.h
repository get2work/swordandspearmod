#pragma once
#include <functional>//
#include <Windows.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <DirectXMath.h>
#include <DirectXColors.h> // color https://github.com/microsoft/DirectXMath/
#include "shader.h"
#include "rD3D11_VMT_Indices.h"
#include "rD3D11helpers.h"
#include "MinHook.h"

//https://guidedhacking.com/threads/directx11-d3d11-hook-drawing-template.15252/
#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "d3dcompiler.lib")

class rD3D11
{
public:
	ID3D11Device* pDevice = nullptr;
	IDXGISwapChain* pSwapchain = nullptr;
	ID3D11DeviceContext* pContext = nullptr;
	ID3D11RenderTargetView* pRenderTargetView = nullptr;

	HWND hWnd;
	RECT windowRect;

	D3D11_VIEWPORT pViewports[D3D11_VIEWPORT_AND_SCISSORRECT_OBJECT_COUNT_PER_PIPELINE]{ 0 };
	D3D11_VIEWPORT myViewport;
	DirectX::XMMATRIX mOrtho;

	using fn_present = HRESULT(__stdcall*)(IDXGISwapChain* pThis, UINT SyncInterval, UINT Flags);
	using fn_resize_buffers = HRESULT(__stdcall*)(IDXGISwapChain* pThis, UINT BufferCount, UINT Width, UINT Height, DXGI_FORMAT NewFormat, UINT SwapChainFlags);
	using fn_draw_indexed = void(__stdcall*)(ID3D11DeviceContext* pContext, UINT IndexCount, UINT StartIndexLocation, INT BaseVertexLocation);

	bool DummyDeviceGetPresent();

	//These are all executed inside InitD3Draw()
	bool GetDeviceContextRenderTarget(IDXGISwapChain* pSwapchain);

	bool InitD3DDraw(IDXGISwapChain* pSwapchain); //call this inside the Present() hook

	void CleanupD3D();

	~rD3D11();
};

extern rD3D11 rd11;