#include "pch.h"
#include "directx.h"
#include "globals.h"
#include "hooks.h"

c_directx g_dx;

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

    while (!function_data.h_wnd)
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

auto c_directx::get_device_context_render_target() -> bool
{
    //Get the device, context and render target
    auto hr = p_swapchain->GetDevice(IID_PPV_ARGS(&p_device));

    if (FAILED(hr)) {
        g_globals.print("Failed to get device\n");
        return false;
    }

    p_device->GetImmediateContext(&p_context);
    p_context->OMGetRenderTargets(1, &p_rendertargetview, nullptr);

    // If for some reason we fail to get a render target, create one.
    if (!p_rendertargetview)
    {
        // Get a pointer to the back buffer for the render target view
        ID3D11Texture2D* pBackbuffer = nullptr;
        hr = p_swapchain->GetBuffer(0, IID_PPV_ARGS(&pBackbuffer));
        if (FAILED(hr))
            return false;

        // Create render target view
        hr = p_device->CreateRenderTargetView(pBackbuffer, nullptr, &p_rendertargetview);
        pBackbuffer->Release();
        if (FAILED(hr))
            return false;

        // Make sure our render target is set, only needed if creating our own, if it already exists just use the original
        p_context->OMSetRenderTargets(1, &p_rendertargetview, nullptr);
    }

    return true;
}


bool c_directx::init_dx_draw(IDXGISwapChain* p_swapchain)
{
	this->p_swapchain = p_swapchain;

	if (!get_device_context_render_target()) return false;

	return true;
}

bool c_directx::device_get_present()
{
	auto sd = DXGI_SWAP_CHAIN_DESC{ NULL };
	sd.BufferCount = 1;
	sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	sd.OutputWindow = find_current_process_window();
	sd.Windowed = TRUE;
	sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;
	sd.SampleDesc.Count = 1;

	ID3D11Device* p_new_device = nullptr;
	IDXGISwapChain* p_new_swapchain = nullptr;

	const auto& hr = D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, nullptr, 0, D3D11_SDK_VERSION, &sd, &p_new_swapchain, &p_new_device, nullptr, nullptr);

    //ignore eror related to output window //TODO: fix this little issue with window handle
	if (GetLastError() == 0x594) SetLastError(0);

	if (FAILED(hr)) return false;

	auto pVMT = *(void***)p_new_swapchain;

	// Get Present's address out of vmt

	g_hk.p_present = (fn_present)(pVMT[(UINT)IDXGISwapChainVMT::Present]);
	g_hk.p_resizebuffers = (fn_resize_buffers)(pVMT[(UINT)IDXGISwapChainVMT::ResizeBuffers]);
	g_hk.p_drawindexed = (fn_draw_indexed)(pVMT[(UINT)IDXGISwapChainVMT::GetDesc]);

	// got what we need, we can release device and swapchain now
	//safe_release(p_new_swapchain);
	safe_release(p_new_device);

	return true;
}

auto c_directx::cleanup_dx() -> void
{
}

c_directx::~c_directx()
{
    cleanup_dx();
}