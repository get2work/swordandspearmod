#pragma once
#include "pch.h"
#include "rD3D11.h"

namespace SDK {
	class UObject;
	class UFunction;
}

class c_hooks {
public:
	typedef void* (*fn_eval_script)(void*, void*, const char*, int, int);
	fn_eval_script o_eval_script;

	typedef void* (*fn_proc_event)(const SDK::UObject*, SDK::UFunction*, void*);
	fn_proc_event o_proc_event;

	//hook stuff
	using fn_present = HRESULT(__stdcall*)(IDXGISwapChain* pThis, UINT SyncInterval, UINT Flags);
	fn_present o_present; // Pointer to our trampoline

	using fn_resize_buffers = HRESULT(__stdcall*)(IDXGISwapChain* pThis, UINT BufferCount, UINT Width, UINT Height, DXGI_FORMAT NewFormat, UINT SwapChainFlags);
	fn_resize_buffers o_resize_buffers;

	using fn_draw_indexed = void(__stdcall*)(ID3D11DeviceContext* pContext, UINT IndexCount, UINT StartIndexLocation, INT BaseVertexLocation);
	fn_draw_indexed o_draw_indexed;

	auto hook() ->BOOL;
	auto unhook() ->BOOL;

	//redirect sdk proc event calls to original function
	//added to prevent call when hook failed
	bool hooked_proc_event = false;

	void* p_drawindexed;
	void* p_resizebuffers;
	void* p_present;
	LPVOID* p_newstring = 0x00;
	LPVOID* p_procevent = 0x00;
private:

};

extern c_hooks g_hk;

extern void* hk_eval_script(void* this_, void* Isolate, const char* data, int type, int length);

extern void* hk_proc_event(const SDK::UObject* this_, SDK::UFunction* func, void* params);

extern HRESULT __stdcall hk_present(IDXGISwapChain* pSwapChain, UINT SyncInterval, UINT Flags);

extern void __stdcall hk_draw_indexed(ID3D11DeviceContext* pContext, UINT IndexCount, UINT StartIndexLocation, INT BaseVertexLocation);

extern HRESULT hk_resize_buffers(IDXGISwapChain* pThis, UINT BufferCount, UINT Width, UINT Height, DXGI_FORMAT NewFormat, UINT SwapChainFlags);
