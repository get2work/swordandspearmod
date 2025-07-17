#include "pch.h"
#include "hooks.h"
#include "directx.h"
#include "MinHook.h"
#include "globals.h"

c_hooks g_hk;

auto c_hooks::hook() -> BOOL
{
	MH_Initialize();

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
	/*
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
	*/
	

	auto res = MH_DisableHook(p_resizebuffers);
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