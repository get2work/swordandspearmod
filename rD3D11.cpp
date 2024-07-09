#include "pch.h"
#include "rD3D11.h"
#include "globals.h"
#include "hooks.h"

rD3D11 rd11;

struct param_data
{
    DWORD pid = NULL;
    HWND h_wnd = NULL;
};

static auto find_current_process_window() -> HWND
{
    const auto& dw_pid = GetCurrentProcessId();
    param_data function_data{ 0 };
    function_data.pid = dw_pid;

    EnumWindows([](HWND cur_wnd, LPARAM l_param) -> BOOL {

        auto& data = *(param_data*)l_param;
        auto pid = DWORD{ NULL };

        GetWindowThreadProcessId(cur_wnd, &pid);

        if (pid == data.pid && GetWindow(cur_wnd, GW_OWNER) == HWND(0) && IsWindowVisible(cur_wnd))
        {
            data.h_wnd = cur_wnd;
            //end enumeration since we found the window
            return FALSE;
        }

        return TRUE;

        }, (LPARAM)&function_data
    );

    return function_data.h_wnd;
}

bool rD3D11::GetDeviceContextRenderTarget(IDXGISwapChain* pSwapchain)
{
    //Get the device, context and render target
    auto hr = pSwapchain->GetDevice(IID_PPV_ARGS(&pDevice));

    if (FAILED(hr)) {
        g_globals.print("Failed to get device\n");
        return false;
    }

    pDevice->GetImmediateContext(&pContext);
    pContext->OMGetRenderTargets(1, &pRenderTargetView, nullptr);

    // If for some reason we fail to get a render target, create one.
    if (!pRenderTargetView)
    {
        // Get a pointer to the back buffer for the render target view
        ID3D11Texture2D* pBackbuffer = nullptr;
        hr = pSwapchain->GetBuffer(0, __uuidof(ID3D11Texture2D), reinterpret_cast<void**>(&pBackbuffer));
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
	sd.OutputWindow = find_current_process_window();
	sd.Windowed = TRUE;
	sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;
	sd.SampleDesc.Count = 1;

	ID3D11Device* pDevice = nullptr; //local
	IDXGISwapChain* pSwapchain = nullptr;

	HRESULT hr = D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, nullptr, 0, D3D11_SDK_VERSION, &sd, &pSwapchain, &pDevice, nullptr, nullptr);

	if (GetLastError() == 0x594) SetLastError(0); //ignore eror related to output window //TODO: fix this little issue with window handle

	if (FAILED(hr)) return false;

	auto pVMT = *(void***)pSwapchain;

	// Get Present's address out of vmt

	g_hk.p_present = (fn_present)(pVMT[(UINT)IDXGISwapChainVMT::Present]);
	g_hk.p_resizebuffers = (fn_resize_buffers)(pVMT[(UINT)IDXGISwapChainVMT::ResizeBuffers]);
	g_hk.p_drawindexed = (fn_draw_indexed)(pVMT[(UINT)IDXGISwapChainVMT::GetDesc]);

	// got what we need, we can release device and swapchain now
	//safe_release(pSwapchain);
	safe_release(pDevice);

	return true;
}



void rD3D11::CleanupD3D()
{
}

rD3D11::~rD3D11()
{
	CleanupD3D();
}