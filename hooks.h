#pragma once
#include "pch.h"
#include "directx.h"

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

	typedef long (WINAPI* fn_ldr_load_dll) (PWSTR search_path OPTIONAL,
		PULONG dll_characteristics OPTIONAL,
		PUNICODE_STRING dll_name,
		PVOID* base_address);
	fn_ldr_load_dll o_ldr_load_dll = nullptr;

	typedef HMODULE (WINAPI* fn_loadlibrarya)(LPCSTR lplib_filename);
	fn_loadlibrarya o_load_librarya = nullptr;
	
	typedef HMODULE (WINAPI* fn_load_libraryw)(LPCWSTR lplib_filename);
	fn_load_libraryw o_load_libraryw = nullptr;

	typedef HMODULE (WINAPI* fn_loadlibraryexa)(LPCSTR lpLibFileName, HANDLE hFile, DWORD dwFlags);
	fn_loadlibraryexa o_loadlibraryexa = nullptr;

	typedef HMODULE (WINAPI* fn_loadlibraryexw)(LPCWSTR lpLibFileName, HANDLE hFile, DWORD dwFlags);
	fn_loadlibraryexw o_loadlibraryexw = nullptr;
	
	typedef BOOL (WINAPI* fn_create_processw)(LPCWSTR lpApplicationName, LPWSTR lpCommandLine, LPSECURITY_ATTRIBUTES lpProcessAttributes, LPSECURITY_ATTRIBUTES lpThreadAttributes, BOOL bInheritHandles, DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory, LPSTARTUPINFOW lpStartupInfo, LPPROCESS_INFORMATION lpProcessInformation);
	fn_create_processw o_create_processw = nullptr;

	typedef DWORD (WINAPI* fn_get_proc_address)(HMODULE hModule, LPCSTR lpProcName);
	fn_get_proc_address o_get_proc_address = nullptr;

	typedef HRESULT(WINAPI* fn_present)(IDXGISwapChain* pThis, UINT SyncInterval, UINT Flags);
	fn_present o_present = nullptr;

	typedef HRESULT(WINAPI* fn_resize_buffers)(IDXGISwapChain* pThis, UINT BufferCount, UINT Width, UINT Height, DXGI_FORMAT NewFormat, UINT SwapChainFlags);
	fn_resize_buffers o_resize_buffers = nullptr;

	typedef void(WINAPI* fn_draw_indexed)(ID3D11DeviceContext* pContext, UINT IndexCount, UINT StartIndexLocation, INT BaseVertexLocation);
	fn_draw_indexed o_draw_indexed = nullptr;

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
	LPVOID p_ldrloaddll = 0x00;
	LPVOID p_loadlibraryw = 0x00;
	LPVOID p_loadlibrarya = 0x00;
	LPVOID p_createprocessw = 0x00;
	LPVOID p_loadlibraryexa = 0x00;
	LPVOID p_loadlibraryexw = 0x00;
	LPVOID p_getprocaddress = 0x00;
private:

};

extern c_hooks g_hk;

extern void run_custom_script();

extern long WINAPI hk_ldr_load_dll(PWSTR search_path OPTIONAL, PULONG dll_characteristics OPTIONAL, PUNICODE_STRING dll_name, PVOID* base_address);

extern void* hk_eval_script(void* this_, void* Isolate, const char* data, int type, int length);

extern void* hk_proc_event(const SDK::UObject* this_, SDK::UFunction* func, void* params);

extern HRESULT WINAPI hk_present(IDXGISwapChain* pSwapChain, UINT SyncInterval, UINT Flags);

extern void WINAPI hk_draw_indexed(ID3D11DeviceContext* pContext, UINT IndexCount, UINT StartIndexLocation, INT BaseVertexLocation);

extern HRESULT hk_resize_buffers(IDXGISwapChain* pThis, UINT BufferCount, UINT Width, UINT Height, DXGI_FORMAT NewFormat, UINT SwapChainFlags);

extern HMODULE WINAPI hk_load_librarya(LPCSTR lplib_filename);

extern HMODULE WINAPI hk_load_libraryw(LPCWSTR lplib_filename);

extern BOOL WINAPI hk_createprocessw(LPCWSTR lpApplicationName, LPWSTR lpCommandLine, LPSECURITY_ATTRIBUTES lpProcessAttributes, LPSECURITY_ATTRIBUTES lpThreadAttributes, BOOL bInheritHandles, DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory, LPSTARTUPINFOW lpStartupInfo, LPPROCESS_INFORMATION lpProcessInformation);

extern DWORD WINAPI hk_get_proc_address(HMODULE hModule, LPCSTR lpProcName);

extern HMODULE WINAPI hk_loadlibraryexa(LPCSTR lpLibFileName, HANDLE hFile, DWORD dwFlags);

extern HMODULE WINAPI hk_loadlibraryexw(LPCWSTR lpLibFileName, HANDLE hFile, DWORD dwFlags);