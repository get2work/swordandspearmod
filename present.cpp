#include "pch.h"
#include "directx.h"
#include <imgui.h>
#include "imgui/imgui_impl_dx11.h"
#include "imgui/imgui_impl_win32.h"
#include "globals.h"
#include "menu.h"
#include "render.h"
#include "esp.h"
#include "misc.h"

// Forward declaration of ImGui WndProc handler
extern LRESULT ImGui_ImplDX11_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

// Custom window procedure
auto CALLBACK hWndProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) -> LRESULT {
    if (g_globals.unload)
        return CallWindowProc(g_dx.window.proc, hwnd, uMsg, wParam, lParam);

    ImGui_ImplDX11_WndProcHandler(hwnd, uMsg, wParam, lParam);

    return CallWindowProc(g_dx.window.proc, hwnd, uMsg, wParam, lParam);
}

// Hooked Present function
auto WINAPI hk_present(IDXGISwapChain* p_swapchain, UINT sync_interval, UINT flags) -> HRESULT
{
    // Check if unload key is pressed
    if (GetAsyncKeyState(VK_DELETE) & 1 || g_globals.unload) {
        g_globals.unload = true;
        return g_hk.o_present(p_swapchain, sync_interval, flags);
    }

    // Initialize ImGui if not already initialized
    if (!g_menu.initialized_imgui()) {
        if (g_dx.init_dx_draw(p_swapchain)) {
            ImGui::CreateContext();

            ImGuiIO& io = ImGui::GetIO(); (void)io;
            ImGui::GetIO().WantCaptureMouse || ImGui::GetIO().WantTextInput || ImGui::GetIO().WantCaptureKeyboard;
            io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

            g_menu.initialize();

            DXGI_SWAP_CHAIN_DESC Desc;
            p_swapchain->GetDesc(&Desc);
            g_dx.window.hwnd = Desc.OutputWindow;

            ImGui_ImplWin32_Init(g_dx.window.hwnd);
            ImGui_ImplDX11_Init(g_dx.p_device, g_dx.p_context);
            ImGui_ImplDX11_CreateDeviceObjects();

            //io.ImeWindowHandle = WindowHwnd;
            g_dx.window.proc = (WNDPROC)SetWindowLongPtr(g_dx.window.hwnd, GWLP_WNDPROC, (LONG_PTR)hWndProc);

            g_menu.imgui_setup_done();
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

    g_dx.p_context->OMSetRenderTargets(1, &g_dx.p_rendertargetview, NULL);
    ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

    return g_hk.o_present(p_swapchain, sync_interval, flags);
}

// Hooked DrawIndexed function
auto WINAPI hk_draw_indexed(ID3D11DeviceContext* p_context, UINT index_count, UINT start_index_location, INT base_vertex_location) -> void {

}

// Hooked ResizeBuffers function
auto hk_resize_buffers(IDXGISwapChain* p_this, UINT buffer_count, UINT width, UINT height, DXGI_FORMAT new_format, UINT swapchain_flags) -> HRESULT {
    if (g_dx.p_rendertargetview) {
        g_dx.p_context->OMSetRenderTargets(0, 0, 0);
        safe_release(g_dx.p_rendertargetview);
    }

    const auto& orig = g_hk.o_resize_buffers(p_this, buffer_count, width, height, new_format, swapchain_flags);

    if (FAILED(orig)) {
        // Perform error handling here!
        return orig;
    }

    if (!g_dx.p_device || !g_dx.p_context) {
        // Perform error handling here!
        return orig;
    }

    ID3D11Texture2D* p_buffer;
    auto hr = p_this->GetBuffer(0, IID_PPV_ARGS(&p_buffer));

    if (FAILED(hr)) {
        // Perform error handling here!
        return orig;
    }

    hr = g_dx.p_device->CreateRenderTargetView(p_buffer, NULL, &g_dx.p_rendertargetview);
    safe_release(p_buffer);
    // Release the buffer regardless of the result

    if (FAILED(hr)) {
        // Perform error handling here!
        return orig;
    }

    g_dx.p_context->OMSetRenderTargets(1, &g_dx.p_rendertargetview, NULL);

    // Set up the viewport.
    D3D11_VIEWPORT vp = {};
    vp.Width = (FLOAT)width;
    vp.Height = (FLOAT)height;
    vp.MinDepth = 0.0f;
    vp.MaxDepth = 1.0f;
    vp.TopLeftX = 0;
    vp.TopLeftY = 0;
    g_dx.p_context->RSSetViewports(1, &vp);

    g_menu.on_devicelost();
    g_menu.on_devicereset();

    return orig;
}