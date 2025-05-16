#include "pch.h"
#include "hooks.h"
#include "directx.h"
#include "MinHook.h"
#include "globals.h"

c_hooks g_hk;

auto c_hooks::hook() -> BOOL
{
	MH_Initialize();

#ifdef _DEBUG
	/*
	auto h_ntdll = GetModuleHandleW(L"ntdll.dll");

	if (h_ntdll) {
		p_ldrloaddll = (LPVOID)GetProcAddress(h_ntdll, "LdrLoadDll");

		CloseHandle(h_ntdll);
	}

	if (p_ldrloaddll) {
		if (MH_CreateHook(p_ldrloaddll, &hk_ldr_load_dll, (LPVOID*)(&o_ldr_load_dll)) == MH_OK)
		{
			MH_STATUS stat = MH_EnableHook(p_ldrloaddll);
			g_globals.print("LdrLoadDll Hook enabled\n");
		}
		else
		{
			g_globals.print("Failed to hook LdrLoadDll\n");
			return FALSE;
		}
	}
	else
	{
		g_globals.print("Failed to get address of LdrLoadDll\n");
		return FALSE;
	}
	*/
	
	/*
	auto h_kernel32 = GetModuleHandleW(L"kernel32.dll");

	if (h_kernel32) {
		p_loadlibrarya = (LPVOID)GetProcAddress(h_kernel32, "LoadLibraryA");
		p_loadlibraryexa = (LPVOID)GetProcAddress(h_kernel32, "LoadLibraryExA");
		p_loadlibraryw = (LPVOID)GetProcAddress(h_kernel32, "LoadLibraryW");
		p_loadlibraryexw = (LPVOID)GetProcAddress(h_kernel32, "LoadLibraryExW");
		p_createprocessw = (LPVOID)GetProcAddress(h_kernel32, "CreateProcessW");
		p_getprocaddress = (LPVOID)GetProcAddress(h_kernel32, "GetProcAddress");

		CloseHandle(h_kernel32);
	}

	if (p_loadlibrarya) {
		if (MH_CreateHook(p_loadlibrarya, &hk_load_librarya, (LPVOID*)(&o_load_librarya)) == MH_OK)
		{
			MH_STATUS stat = MH_EnableHook(p_loadlibrarya);
			g_globals.print("LoadLibraryA Hook enabled\n");
		}
		else
		{
			g_globals.print("Failed to hook LoadLibraryA\n");
			return FALSE;
		}
	}
	else
	{
		g_globals.print("Failed to get address of LoadLibraryA\n");
		return FALSE;
	}

	if (p_loadlibraryw) {
		if (MH_CreateHook(p_loadlibraryw, &hk_load_libraryw, (LPVOID*)(&o_load_libraryw)) == MH_OK)
		{
			MH_STATUS stat = MH_EnableHook(p_loadlibraryw);
			g_globals.print("LoadLibraryW Hook enabled\n");
		}
		else
		{
			g_globals.print("Failed to hook LoadLibraryW\n");
			return FALSE;
		}
	}
	else
	{
		g_globals.print("Failed to get address of LoadLibraryW\n");
		return FALSE;
	}

	if (p_loadlibraryexa) {
		if (MH_CreateHook(p_loadlibraryexa, &hk_loadlibraryexa, (LPVOID*)(&o_loadlibraryexa)) == MH_OK)
		{
			MH_STATUS stat = MH_EnableHook(p_loadlibraryexa);
			g_globals.print("LoadLibraryExA Hook enabled\n");
		}
		else
		{
			g_globals.print("Failed to hook LoadLibraryExA\n");
			return FALSE;
		}
	}
	else
	{
		g_globals.print("Failed to get address of LoadLibraryExA\n");
		return FALSE;
	}

	if (p_loadlibraryexw) {
		if (MH_CreateHook(p_loadlibraryexw, &hk_loadlibraryexw, (LPVOID*)(&o_loadlibraryexw)) == MH_OK)
		{
			MH_STATUS stat = MH_EnableHook(p_loadlibraryexw);
			g_globals.print("LoadLibraryExW Hook enabled\n");
		}
		else
		{
			g_globals.print("Failed to hook LoadLibraryExW\n");
			return FALSE;
		}
	}
	else
	{
		g_globals.print("Failed to get address of LoadLibraryExW\n");
		return FALSE;
	}

	if (p_createprocessw) {
		if (MH_CreateHook(p_createprocessw, &hk_createprocessw, (LPVOID*)(&o_create_processw)) == MH_OK)
		{
			MH_STATUS stat = MH_EnableHook(p_createprocessw);
			g_globals.print("CreateProcessW Hook enabled\n");
		}
		else
		{
			g_globals.print("Failed to hook CreateProcessW\n");
			return FALSE;
		}
	}
	else
	{
		g_globals.print("Failed to get address of CreateProcessW\n");
		return FALSE;
	}

	if (p_getprocaddress) {
		if (MH_CreateHook(p_getprocaddress, &hk_get_proc_address, (LPVOID*)(&o_get_proc_address)) == MH_OK)
		{
			MH_STATUS stat = MH_EnableHook(p_getprocaddress);
			g_globals.print("GetProcAddress Hook enabled\n");
		}
		else
		{
			g_globals.print("Failed to hook GetProcAddress\n");
			return FALSE;
		}
	}
	else
	{
		g_globals.print("Failed to get address of GetProcAddress\n");
		return FALSE;
	}*/

#endif

	g_globals.print("[?] Finding DirectX11 Device..\n");
	if (g_dx.device_get_present()) {
		g_globals.print("[+] DirectX11 Device found!\n");
		g_globals.print("\t[+] Present: %p\n", p_present);
		g_globals.print("\t[+] ResizeBuffers: %p\n", p_resizebuffers);
		g_globals.print("\t[+] DrawIndexed: %p\n", p_drawindexed);
	}
	else {
		g_globals.print("[!] Failed to locate DirectX11 Device... exiting\n");
		std::this_thread::sleep_for(std::chrono::milliseconds(5000));
		return FALSE;
	}

	if (MH_CreateHook(p_present, &hk_present, (LPVOID*)(&o_present)) == MH_OK)
	{
		MH_STATUS stat = MH_EnableHook(p_present);
		g_globals.print("[+] hkPresent Hook enabled\n");
	}
	else
	{
		g_globals.print("[!] Failed to hook hkPresent at %p\n", p_present);
		return FALSE;
	}

	if (MH_CreateHook(p_resizebuffers, &hk_resize_buffers, (LPVOID*)(&o_resize_buffers)) == MH_OK)
	{
		MH_STATUS stat = MH_EnableHook(p_resizebuffers);
		g_globals.print("[+] hkResizeBuffers Hook enabled\n");
	}
	else
	{
		g_globals.print("[!] Failed to hook hkResizeBuffers at %p\n", p_resizebuffers);
		return FALSE;
	}

	auto result = MH_CreateHook(p_drawindexed, &hk_draw_indexed, (LPVOID*)(&o_draw_indexed));
	if (result == MH_OK)
	{
		MH_STATUS stat = MH_EnableHook(p_drawindexed);
		g_globals.print("[+] hkDrawIndexed Hook enabled\n");
	}
	else
	{
		g_globals.print("[!] Failed to hook hkDrawIndexed at %p\n", p_drawindexed);
		g_globals.print("\t[!] Address: %p\n", p_drawindexed);
		g_globals.print("\t[!] Status: %s\n", MH_StatusToString(result));
		return FALSE;
	}

	while (!g_mem.init()) {
		g_globals.print("[!] Failed to initialize memory system. Retrying in 0.5s\n");
		std::this_thread::sleep_for(std::chrono::milliseconds(500));
	}

	p_newstring = reinterpret_cast<LPVOID*>(g_mem.offset_newstring);
	p_procevent = reinterpret_cast<LPVOID*>(g_mem.offset_procevent);

	while (!hooked_proc_event) {
		if (MH_CreateHook(p_procevent, &hk_proc_event, (LPVOID*)(&o_proc_event)) == MH_OK)
		{
			MH_STATUS stat = MH_EnableHook(p_procevent);
			g_globals.print("[+] ProcessEvent Hook enabled\n");
			hooked_proc_event = true;
		}
		else
		{
			g_globals.print("[!] Failed to create ProcessEvent. Retrying in 0.5s\n");
			std::this_thread::sleep_for(std::chrono::milliseconds(500));
		}
	}

	if (MH_CreateHook(p_newstring, &hk_eval_script, (LPVOID*)(&o_eval_script)) == MH_OK)
	{
		MH_STATUS stat = MH_EnableHook(p_newstring);
		g_globals.print("[+] NewString Hook enabled\n");
	}
	else
	{
		g_globals.print("[!] Failed to hook NewString\n");
		return FALSE;
	}

	return TRUE;
}

auto c_hooks::unhook() -> BOOL
{

#ifdef _DEBUG

	/*
	auto debug_res = MH_DisableHook(p_ldrloaddll);

	if (debug_res != MH_OK) {
		g_globals.print("Failed to disable ldrloaddll hook: %d\n", debug_res);
		system("pause");
		return FALSE;
	}
	*/
	
	/*
	auto debug_res = MH_DisableHook(p_loadlibraryw);
	if (debug_res != MH_OK) {
		g_globals.print("Failed to disable loadlibraryw hook: %d\n", debug_res);
		system("pause");
		return FALSE;
	}

	debug_res = MH_DisableHook(p_loadlibraryexw);
	if (debug_res != MH_OK) {
		g_globals.print("Failed to disable loadlibraryexw hook: %d\n", debug_res);
		system("pause");
		return FALSE;
	}

	debug_res = MH_DisableHook(p_createprocessw);
	if (debug_res != MH_OK) {
		g_globals.print("Failed to disable createprocessw hook: %d\n", debug_res);
		system("pause");
		return FALSE;
	}

	debug_res = MH_DisableHook(p_getprocaddress);
	if (debug_res != MH_OK) {
		g_globals.print("Failed to disable getprocaddress hook: %d\n", debug_res);
		system("pause");
		return FALSE;
	}
	*/
#endif

	auto res = MH_DisableHook(p_procevent);
	if (res != MH_OK) {
		g_globals.print("[!] Failed to disable present hook: %d\n", MH_StatusToString(res));
		system("pause");
		return FALSE;
	}

	res = MH_DisableHook(p_newstring);
	if (res != MH_OK) {
		g_globals.print("[!] Failed to disable present hook: %d\n", MH_StatusToString(res));
		system("pause");
		return FALSE;
	}

	res = MH_DisableHook(p_resizebuffers);
	if (res != MH_OK) {
		g_globals.print("[!] Failed to disable p_resizebuffers hook: %d\n", MH_StatusToString(res));
		system("pause");
		return FALSE;
	}

	res = MH_DisableHook(p_drawindexed);
	if (res != MH_OK) {
		g_globals.print("[!] Failed to disable p_drawindexed hook: %d\n", MH_StatusToString(res));
		system("pause");
		return FALSE;
	}

	res = MH_DisableHook(p_present);
	if (res != MH_OK) {
		g_globals.print("[!] Failed to disable present hook: %s\n", MH_StatusToString(res));
		system("pause");
		return FALSE;
	}

	MH_Uninitialize();

	return TRUE;

}