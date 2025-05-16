#pragma once
#include <functional>
#include <Windows.h>
#include <d3d11.h>
#include "d3d11_vmt_indices.h"
#include "MinHook.h"

#pragma comment(lib, "d3d11.lib")

#define safe_release(p) if (p) { p->Release(); p = nullptr; }

class c_directx
{
public:
	ID3D11Device* p_device = nullptr;
	IDXGISwapChain* p_swapchain = nullptr;
	ID3D11DeviceContext* p_context = nullptr;
	ID3D11RenderTargetView* p_rendertargetview = nullptr;

	using fn_present = HRESULT(__stdcall*)(IDXGISwapChain* p_this, UINT sync_interval, UINT flags);
	using fn_resize_buffers = HRESULT(__stdcall*)(IDXGISwapChain* p_this, UINT buffer_count, UINT width, UINT height, DXGI_FORMAT new_format, UINT swapchain_flags);
	using fn_draw_indexed = void(__stdcall*)(ID3D11DeviceContext* p_context, UINT index_count, UINT start_index_location, INT base_vertex_location);

	auto device_get_present() -> bool;

	//These are all executed inside InitD3Draw()
	auto get_device_context_render_target() -> bool;

	auto init_dx_draw(IDXGISwapChain* p_swapchain) -> bool; //call this inside the Present() hook

	auto cleanup_dx() -> void;

	struct s_window {
		WNDPROC proc;
		int width;
		int height;
		LPCSTR title;
		LPCSTR class_name;
		LPCSTR path;
		HWND hwnd;
	}; s_window window;

	~c_directx();
};

extern c_directx g_dx;