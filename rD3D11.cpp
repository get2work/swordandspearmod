#include "pch.h"
#include "rD3D11.h"
#include "globals.h"

bool rD3D11::GetDeviceContextRenderTarget(IDXGISwapChain* pSwapchain)
{
	//Get the device, context and render target
	HRESULT hr = pSwapchain->GetDevice(__uuidof(ID3D11Device), (void**)&pDevice);
	if (FAILED(hr))
		return false;

	pDevice->GetImmediateContext(&pContext);
	pContext->OMGetRenderTargets(1, &pRenderTargetView, nullptr);

	// If for some reason we fail to get a render target, create one.
	if (!pRenderTargetView)
	{
		// Get a pointer to the back buffer for the render target view
		ID3D11Texture2D* pBackbuffer = nullptr;
		auto hr = pSwapchain->GetBuffer(0, __uuidof(ID3D11Texture2D), reinterpret_cast<void**>(&pBackbuffer));
		if (FAILED(hr))
			return false;

		// Create render target view
		hr = pDevice->CreateRenderTargetView(pBackbuffer, nullptr, &pRenderTargetView);
		pBackbuffer->Release();
		if (FAILED(hr))
			return false;

		// Make sure our render target is set, only needed if creating our own, if it already exists just use the original
		pContext->OMSetRenderTargets(1, &pRenderTargetView, nullptr);
	}
	return true;
}


bool rD3D11::InitD3DDraw(IDXGISwapChain* pSwapchain)
{
	this->pSwapchain = pSwapchain;

	if (!GetDeviceContextRenderTarget(pSwapchain)) return false;

	return true;
}

bool rD3D11::DummyDeviceGetPresent()
{
	DXGI_SWAP_CHAIN_DESC sd{ 0 };
	sd.BufferCount = 1;
	sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	sd.OutputWindow = GetDesktopWindow();
	sd.Windowed = TRUE;
	sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;
	sd.SampleDesc.Count = 1;

	ID3D11Device* pDevice = nullptr; //local
	IDXGISwapChain* pSwapchain = nullptr;

	HRESULT hr = D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, nullptr, 0, D3D11_SDK_VERSION, &sd, &pSwapchain, &pDevice, nullptr, nullptr);

	if (GetLastError() == 0x594) SetLastError(0); //ignore eror related to output window //TODO: fix this little issue with window handle

	if (FAILED(hr)) return false;

	void** pVMT = *(void***)pSwapchain;

	// Get Present's address out of vmt
	oPresent = (fnPresent)(pVMT[(UINT)IDXGISwapChainVMT::Present]);
	oResizeBuffers = (fnResizeBuffers)(pVMT[(UINT)IDXGISwapChainVMT::ResizeBuffers]);
	oDrawIndexed = (fnDrawIndexed)(pVMT[(UINT)IDXGISwapChainVMT::GetDesc]);

	// got what we need, we can release device and swapchain now
	//safe_release(pSwapchain);
	safe_release(pDevice);

	return true;
}

bool rD3D11::HookD3D()
{
	if (MH_CreateHook(oPresent, &hkPresent, (LPVOID*)(&oPresentTramp)) == MH_OK)
	{
		MH_STATUS stat = MH_EnableHook(oPresent);
		printf("Status: %d\n", stat);
		printf("hkPresent Hook enabled\n");
	}
	else
	{
		return false;
		printf("Failed to hook hkPresent\n");
	}

	if (MH_CreateHook(oResizeBuffers, &hkResizeBuffers, (LPVOID*)(&oResizeBuffersTramp)) == MH_OK)
	{
		MH_STATUS stat = MH_EnableHook(oResizeBuffers);
		printf("Status: %d\n", stat);
		printf("hkResizeBuffers Hook enabled\n");
	}
	else
	{
		return false;
		printf("Failed to hook hkResizeBuffers\n");
	}

	if (MH_CreateHook(oDrawIndexed, &hkDrawIndexed, (LPVOID*)(&oDrawIndexedTramp)) == MH_OK)
	{
		MH_STATUS stat = MH_EnableHook(oDrawIndexed);
		printf("Status: %d\n", stat);
		printf("hkDrawIndexed Hook enabled\n");
	}
	else
	{
		return false;
		printf("Failed to hook hkDrawIndexed\n");
	}
	return true;
}

void rD3D11::UnHook()
{

}

HWND FindMainWindow(DWORD dwPID)
{
	HandleData handleData{ 0 };
	handleData.pid = dwPID;
	EnumWindows(EnumWindowsCallback, (LPARAM)&handleData);
	return handleData.hWnd;
}

BOOL CALLBACK EnumWindowsCallback(HWND hWnd, LPARAM lParam)
{
	HandleData& data = *(HandleData*)lParam;
	DWORD pid = 0;
	GetWindowThreadProcessId(hWnd, &pid);
	if (pid == data.pid && GetWindow(hWnd, GW_OWNER) == HWND(0) && IsWindowVisible(hWnd))
	{
		globals::h_wnd = hWnd;
		data.hWnd = hWnd;
		return FALSE;
	}

	return TRUE;
}

void rD3D11::CleanupD3D()
{
}

rD3D11::~rD3D11()
{
	UnHook();
	CleanupD3D();
}