#include "pch.h"
#include "rD3D11.h"
#include "imgui/imgui.h"
#include "imgui/imgui_impl_dx11.h"
#include "imgui/imgui_impl_win32.h"
#include "globals.h"
#include "menu.h"
#include "render.h"
#include "esp.h"
#include "misc.h"

bool ImGui_Initialised = false;
WNDCLASSEX WindowClass;
HWND WindowHwnd;

namespace Process {
    WNDPROC WndProc;
    int WindowWidth;
    int WindowHeight;
    LPCSTR Title;
    LPCSTR ClassName;
    LPCSTR Path;
}

bool InitWindow() {
    WindowClass.cbSize = sizeof(WNDCLASSEX);
    WindowClass.style = CS_HREDRAW | CS_VREDRAW;
    WindowClass.lpfnWndProc = DefWindowProc;
    WindowClass.cbClsExtra = 0;
    WindowClass.cbWndExtra = 0;
    WindowClass.hInstance = GetModuleHandle(NULL);
    WindowClass.hIcon = NULL;
    WindowClass.hCursor = NULL;
    WindowClass.hbrBackground = NULL;
    WindowClass.lpszMenuName = NULL;
    WindowClass.lpszClassName = L"MJ";
    WindowClass.hIconSm = NULL;
    RegisterClassEx(&WindowClass);
    WindowHwnd = CreateWindow(WindowClass.lpszClassName, L"DirectX Window", WS_OVERLAPPEDWINDOW, 0, 0, 100, 100, NULL, NULL, WindowClass.hInstance, NULL);
    if (WindowHwnd == NULL) {
        return false;
    }
    return true;
}

extern LRESULT ImGui_ImplDX11_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

LRESULT CALLBACK hWndProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    if (globals::unload)
        return CallWindowProc(Process::WndProc, hwnd, uMsg, wParam, lParam);

    ImGuiIO& io = ImGui::GetIO();
    ImGui_ImplDX11_WndProcHandler(hwnd, uMsg, wParam, lParam);

    //if (io.WantCaptureMouse && (uMsg == WM_LBUTTONDOWN || uMsg == WM_XBUTTONDOWN || uMsg == WM_XBUTTONUP || uMsg == WM_MOUSELAST || uMsg == WM_MOUSEFIRST || uMsg == WM_LBUTTONUP || uMsg == WM_RBUTTONDOWN || uMsg == WM_RBUTTONUP || uMsg == WM_MBUTTONDOWN || uMsg == WM_MBUTTONUP || uMsg == WM_MOUSEWHEEL || uMsg == WM_MOUSEMOVE))
    //{
    //    return TRUE;
    //}

    return CallWindowProc(Process::WndProc, hwnd, uMsg, wParam, lParam);
}

HRESULT __stdcall hk_present(IDXGISwapChain* pSwapChain, UINT SyncInterval, UINT Flags)
{
    if (GetAsyncKeyState(VK_DELETE) & 1) {
        globals::unload = true;
        return g_hk.o_present(pSwapChain, SyncInterval, Flags);
    }

    if (globals::unload)
        return g_hk.o_present(pSwapChain, SyncInterval, Flags);

    if (!ImGui_Initialised) {
        if (rd11.InitD3DDraw(pSwapChain)) {
            ImGui::CreateContext();

            ImGuiIO& io = ImGui::GetIO(); (void)io;
            ImGui::GetIO().WantCaptureMouse || ImGui::GetIO().WantTextInput || ImGui::GetIO().WantCaptureKeyboard;
            io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

            DXGI_SWAP_CHAIN_DESC Desc;
            pSwapChain->GetDesc(&Desc);
            WindowHwnd = Desc.OutputWindow;

            ImGui_ImplWin32_Init(WindowHwnd);
            ImGui_ImplDX11_Init(rd11.pDevice, rd11.pContext);
            ImGui_ImplDX11_CreateDeviceObjects();

            ImGui::GetIO().ImeWindowHandle = WindowHwnd;
            Process::WndProc = (WNDPROC)SetWindowLongPtr(WindowHwnd, GWLP_WNDPROC, (LONG_PTR)hWndProc);

            g_menu.initialize();

            ImGui_Initialised = true;
        }
    }

    if (GetAsyncKeyState(VK_INSERT) & 1) {
        g_menu.toggle();
    }

    ImGui_ImplDX11_NewFrame();
    ImGui_ImplWin32_NewFrame();

    ImGui::NewFrame();

    if (g_mem.threads_complete >= 3) {
        g_menu.update_key_states();

        g_menu.render();

        g_misc.run();
        g_esp.main();
    }
    else {
        g_render.render_text(ImGui::GetForegroundDrawList(), "Loading...", ImVec2(200, 200), 64, g_menu.get_u32(SDK::FColor(0, 255, 0, 255)));
    }

    ImGui::Render();

    rd11.pContext->OMSetRenderTargets(1, &rd11.pRenderTargetView, NULL);
    ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

	return g_hk.o_present(pSwapChain, SyncInterval, Flags);
}

void __stdcall hk_draw_indexed(ID3D11DeviceContext* pContext, UINT IndexCount, UINT StartIndexLocation, INT BaseVertexLocation) {
    //rd11.oDrawIndexedTramp(pContext, IndexCount, StartIndexLocation, BaseVertexLocation);
}

HRESULT hk_resize_buffers(IDXGISwapChain* pThis, UINT BufferCount, UINT Width, UINT Height, DXGI_FORMAT NewFormat, UINT SwapChainFlags) {
    if (rd11.pRenderTargetView) {
        rd11.pContext->OMSetRenderTargets(0, 0, 0);
        rd11.pRenderTargetView->Release();
    }

    HRESULT hr = g_hk.o_resize_buffers(pThis, BufferCount, Width, Height, NewFormat, SwapChainFlags);

    if (!rd11.pDevice || !rd11.pRenderTargetView || !rd11.pContext)
        return hr;

    ID3D11Texture2D* pBuffer;
    if (FAILED(pThis->GetBuffer(0, __uuidof(ID3D11Texture2D), 
        (void**)&pBuffer)))
        return hr;
    // Perform error handling here!

    if (FAILED(rd11.pDevice->CreateRenderTargetView(pBuffer, NULL,
        &rd11.pRenderTargetView)))
        return hr;

    // Perform error handling here!
    pBuffer->Release();

    rd11.pContext->OMSetRenderTargets(1, &rd11.pRenderTargetView, NULL);

    // Set up the viewport.
    D3D11_VIEWPORT vp;
    vp.Width = (FLOAT)Width;
    vp.Height = (FLOAT)Height;
    vp.MinDepth = 0.0f;
    vp.MaxDepth = 1.0f;
    vp.TopLeftX = 0;
    vp.TopLeftY = 0;
    rd11.pContext->RSSetViewports(1, &vp);

    g_menu.on_devicelost();
    g_menu.on_devicereset();

    return hr;
}