#include "pch.h"
#include "hooks.h"
#include "rD3D11.h"
#include "MinHook.h"
#include "globals.h"

c_hooks g_hk;

auto c_hooks::hook() -> BOOL
{
	MH_Initialize();

	if (MH_CreateHook(p_present, &hk_present, (LPVOID*)(&o_present)) == MH_OK)
	{
		MH_STATUS stat = MH_EnableHook(p_present);
		globals::print("Status: %d\n", stat);
		globals::print("hkPresent Hook enabled\n");
	}
	else
	{
		globals::print("Failed to hook hkPresent\n");
		return FALSE;
	}

	if (MH_CreateHook(p_resizebuffers, &hk_resize_buffers, (LPVOID*)(&o_resize_buffers)) == MH_OK)
	{
		MH_STATUS stat = MH_EnableHook(p_resizebuffers);
		globals::print("Status: %d\n", stat);
		globals::print("hkResizeBuffers Hook enabled\n");
	}
	else
	{
		globals::print("Failed to hook hkResizeBuffers\n");
		return FALSE;
	}

	if (MH_CreateHook(p_drawindexed, &hk_draw_indexed, (LPVOID*)(&o_draw_indexed)) == MH_OK)
	{
		MH_STATUS stat = MH_EnableHook(p_drawindexed);
		globals::print("Status: %d\n", stat);
		globals::print("hkDrawIndexed Hook enabled\n");
	}
	else
	{
		globals::print("Failed to hook hkDrawIndexed\n");
		return FALSE;
	}

	while (!g_mem.init()) {
		globals::print("Failed to initialize memory system. Retrying in 0.5s\n");
		std::this_thread::sleep_for(std::chrono::milliseconds(500));
	}

	p_newstring = reinterpret_cast<LPVOID*>(g_mem.offset_newstring);
	globals::print("Base of newstring %p\n", p_newstring);
	p_procevent = reinterpret_cast<LPVOID*>(g_mem.offset_procevent);
	globals::print("Base of proc_event %p\n", p_procevent);

	while (!hooked_proc_event) {
		if (MH_CreateHook(p_procevent, &hk_proc_event, (LPVOID*)(&o_proc_event)) == MH_OK)
		{
			globals::print("Created ProcessEvent Hook.\n");
			MH_STATUS stat = MH_EnableHook(p_procevent);
			globals::print("Status: %d\n", stat);
			globals::print("ProcessEvent Hook enabled\n");
			hooked_proc_event = true;
		}
		else
		{
			globals::print("Failed to create ProcessEvent. Retrying in 0.5s\n");
			std::this_thread::sleep_for(std::chrono::milliseconds(500));
		}
	}

	if (MH_CreateHook(p_newstring, &hk_eval_script, (LPVOID*)(&o_eval_script)) == MH_OK)
	{
		MH_STATUS stat = MH_EnableHook(p_newstring);
		globals::print("Status: %d\n", stat);
		globals::print("NewString Hook enabled\n");
	}
	else
	{
		globals::print("Failed to hook NewString\n");
		return FALSE;
	}
	return TRUE;
}

auto c_hooks::unhook() -> BOOL
{
	if (auto res = MH_DisableHook(p_present) != MH_OK) {
		globals::print("Failed to disable present hook: %d\n", res);
		system("pause");
		return FALSE;
	}

	if (auto res = MH_DisableHook(p_resizebuffers) != MH_OK) {
		globals::print("Failed to disable p_resizebuffers hook: %d\n", res);
		system("pause");
		return FALSE;
	}

	if (auto res = MH_DisableHook(p_drawindexed) != MH_OK) {
		globals::print("Failed to disable p_drawindexed hook: %d\n", res);
		system("pause");
		return FALSE;
	}

	if (auto res = MH_DisableHook(p_procevent) != MH_OK) {
		globals::print("Failed to disable present hook: %d\n", res);
		system("pause");
		return FALSE;
	}

	if (auto res = MH_DisableHook(p_newstring) != MH_OK) {
		globals::print("Failed to disable present hook: %d\n", res);
		system("pause");
		return FALSE;
	}

	MH_Uninitialize();

	return TRUE;

}