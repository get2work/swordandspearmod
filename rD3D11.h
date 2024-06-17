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

HRESULT __stdcall hkPresent(IDXGISwapChain* pThis, UINT SyncInterval, UINT Flags);
HRESULT __stdcall hkResizeBuffers(IDXGISwapChain* pThis, UINT BufferCount, UINT Width, UINT Height, DXGI_FORMAT NewFormat, UINT SwapChainFlags);
void __stdcall hkDrawIndexed(ID3D11DeviceContext* pContext, UINT IndexCount, UINT StartIndexLocation, INT BaseVertexLocation);

class rD3D11;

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

	//hook stuff
	using fnPresent = HRESULT(__stdcall*)(IDXGISwapChain* pThis, UINT SyncInterval, UINT Flags);
	void* oPresent;					// Pointer to the original Present function
	fnPresent oPresentTramp;		// Pointer to our trampoline

	using fnResizeBuffers = HRESULT(__stdcall*)(IDXGISwapChain* pThis, UINT BufferCount, UINT Width, UINT Height, DXGI_FORMAT NewFormat, UINT SwapChainFlags);
	void* oResizeBuffers;
	fnResizeBuffers oResizeBuffersTramp;

	using fnDrawIndexed = void(__stdcall*)(ID3D11DeviceContext* pContext, UINT IndexCount, UINT StartIndexLocation, INT BaseVertexLocation);
	void* oDrawIndexed;
	fnDrawIndexed oDrawIndexedTramp;

	bool DummyDeviceGetPresent();
	bool HookD3D();
	
	//These are all executed inside InitD3Draw()
	bool GetDeviceContextRenderTarget(IDXGISwapChain* pSwapchain);

	bool InitD3DDraw(IDXGISwapChain* pSwapchain); //call this inside the Present() hook

	void CleanupD3D();
	void UnHook();

	~rD3D11();
};

extern rD3D11 rd11;