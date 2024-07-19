#include "pch.h"
#include "rD3D11.h"
#include <imgui.h>
#include "imgui/imgui_impl_dx11.h"
#include "imgui/imgui_impl_win32.h"
#include "globals.h"
#include "menu.h"
#include "render.h"
#include "esp.h"
#include "misc.h"

// Flag to check if ImGui has been initialized
bool ImGui_Initialised = false;

// Window class and handle
HWND WindowHwnd;

namespace Process {
    WNDPROC WndProc;
    int WindowWidth;
    int WindowHeight;
    LPCSTR Title;
    LPCSTR ClassName;
    LPCSTR Path;
}

// Forward declaration of ImGui WndProc handler
extern LRESULT ImGui_ImplDX11_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

// Custom window procedure
LRESULT CALLBACK hWndProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    if (g_globals.unload)
        return CallWindowProc(Process::WndProc, hwnd, uMsg, wParam, lParam);

    ImGui_ImplDX11_WndProcHandler(hwnd, uMsg, wParam, lParam);

    return CallWindowProc(Process::WndProc, hwnd, uMsg, wParam, lParam);
}

// Hooked Present function
HRESULT WINAPI hk_present(IDXGISwapChain* pSwapChain, UINT SyncInterval, UINT Flags)
{
    // Check if unload key is pressed
    if (GetAsyncKeyState(VK_DELETE) & 1) {
        g_globals.unload = true;
        return g_hk.o_present(pSwapChain, SyncInterval, Flags);
    }

    // Check if unload flag is set
    if (g_globals.unload)
        return g_hk.o_present(pSwapChain, SyncInterval, Flags);

    // Initialize ImGui if not already initialized
    if (!ImGui_Initialised) {
        if (rd11.InitD3DDraw(pSwapChain)) {
            ImGui::CreateContext();

            ImGuiIO& io = ImGui::GetIO(); (void)io;
            ImGui::GetIO().WantCaptureMouse || ImGui::GetIO().WantTextInput || ImGui::GetIO().WantCaptureKeyboard;
            io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

            g_menu.initialize();

            DXGI_SWAP_CHAIN_DESC Desc;
            pSwapChain->GetDesc(&Desc);
            WindowHwnd = Desc.OutputWindow;

            ImGui_ImplWin32_Init(WindowHwnd);
            ImGui_ImplDX11_Init(rd11.pDevice, rd11.pContext);
            ImGui_ImplDX11_CreateDeviceObjects();

            //io.ImeWindowHandle = WindowHwnd;
            Process::WndProc = (WNDPROC)SetWindowLongPtr(WindowHwnd, GWLP_WNDPROC, (LONG_PTR)hWndProc);

            ImGui_Initialised = true;
        }
        else {
            g_globals.print("Failed to initialize device\n");
        }
    }

    // Check if toggle key is pressed
    if (GetAsyncKeyState(VK_INSERT) & 1) {
        g_menu.toggle();
    }

    ImGui_ImplDX11_NewFrame();
    ImGui_ImplWin32_NewFrame();

    ImGui::NewFrame();

    // Check if threads are complete
    if (g_mem.threads_complete >= 3) {
        g_menu.update_key_states();

        g_menu.render();

        g_globals.in_game = g_misc.run();

        g_esp.main();
    }
    else {
        g_render.render_text(ImGui::GetForegroundDrawList(), "Loading...", ImVec2(200, 200), 64, g_menu.get_u32(SDK::FColor(0, 255, 0, 255)));
    }

    ImGui::EndFrame();
    ImGui::Render();

    rd11.pContext->OMSetRenderTargets(1, &rd11.pRenderTargetView, NULL);
    ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

    return g_hk.o_present(pSwapChain, SyncInterval, Flags);
}

// Hooked DrawIndexed function
void WINAPI hk_draw_indexed(ID3D11DeviceContext* pContext, UINT IndexCount, UINT StartIndexLocation, INT BaseVertexLocation) {

}

// Hooked ResizeBuffers function
HRESULT hk_resize_buffers(IDXGISwapChain* pThis, UINT BufferCount, UINT Width, UINT Height, DXGI_FORMAT NewFormat, UINT SwapChainFlags) {
    
    if (rd11.pRenderTargetView) {
        rd11.pContext->OMSetRenderTargets(0, 0, 0);
        rd11.pRenderTargetView->Release();
        rd11.pRenderTargetView = nullptr; // Set the pointer to null after releasing
    }

    HRESULT hr = g_hk.o_resize_buffers(pThis, BufferCount, Width, Height, NewFormat, SwapChainFlags);

    if (FAILED(hr)) {
        // Perform error handling here!
        return hr;
    }

    if (!rd11.pDevice || !rd11.pContext) {
        // Perform error handling here!
        return E_FAIL;
    }

    ID3D11Texture2D* pBuffer;
    hr = pThis->GetBuffer(0, IID_PPV_ARGS(&pBuffer));
    if (FAILED(hr)) {
        // Perform error handling here!
        return hr;
    }

    hr = rd11.pDevice->CreateRenderTargetView(pBuffer, NULL, &rd11.pRenderTargetView);
    pBuffer->Release(); // Release the buffer regardless of the result

    if (FAILED(hr)) {
        // Perform error handling here!
        return hr;
    }

    rd11.pContext->OMSetRenderTargets(1, &rd11.pRenderTargetView, NULL);

    // Set up the viewport.
    D3D11_VIEWPORT vp = {};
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