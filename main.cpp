#include "pch.h"
#include "hooks.h"
#include "MinHook.h"
#include "SDK/Engine_classes.hpp"
#include "rD3D11.h"
#include "globals.h"
#include "menu.h"
#include "render.h"
#include <atlstr.h>
#include <thread>
#include <mutex>
#include "esp.h"

#include "SDK/KuroPuertsWrapper_classes.hpp"
#include "SDK/Puerts_classes.hpp"
#include "SDK/KuroUtility_classes.hpp"

FILE* fconsole;

bool initialized_hooks = false;
bool ent_list_thread_gone = false;

DWORD WINAPI UnloadHack(HMODULE h_mod) {

#ifdef _DEBUG
	fclose(stdout);
	if (fconsole) 
		fclose(fconsole);
	FreeConsole();
#endif // DEBUG

	MH_DisableHook(MH_ALL_HOOKS);
	MH_Uninitialize();
	g_menu.shutdown();
	FreeLibraryAndExitThread(h_mod, NULL);

	return TRUE;
}

void load_custom_script() {
	UC::FString ScriptContent = L"\n"
		"const LogW = logger.warn;\n"
		"\n"
		"LogW(`test1234test4321`);\n";

	UC::FString ScriptPath = L"..\\..\\..\\Client\\Content\\Aki\\JavaScript\\Game\\NewWorld\\SceneItem\\test.js";
	SDK::UKuroStaticLibrary::SaveStringToFile(ScriptContent, ScriptPath, false);
	SDK::UKismetStringLibrary* lib = SDK::UKismetStringLibrary::GetDefaultObj();
	SDK::UPuertsBlueprintLibrary* puertLib = SDK::UPuertsBlueprintLibrary::GetDefaultObj();
	SDK::FName module = lib->Conv_StringToName(L"tester");
	SDK::UGameInstance* gameInstance = SDK::UWorld::GetWorld()->OwningGameInstance;
	puertLib->ExecuteModuleInSharedJsEnv(module);
}

DWORD MainThread(HMODULE h_mod)
{
#ifdef _DEBUG
	AllocConsole();
	freopen_s(&fconsole, "CONOUT$", "w", stdout);
#endif // DEBUG
	globals::print("----------------------------\n");

	MH_Initialize();

	while (globals::newstring == 0x00)
	{
		if (globals::base == 0x00)
		{
			globals::base = SDK::InSDKUtils::GetImageBase();
		}

		if (globals::newstring == 0x00)
		{
			if (globals::base == 0x00)
				continue;
			globals::newstring = globals::base + globals::newstring_offset;

		}
		std::this_thread::sleep_for(std::chrono::milliseconds(100));
	}

	globals::proc_event = globals::base + SDK::Offsets::ProcessEvent;

	if (MH_CreateHook(reinterpret_cast<LPVOID*>(globals::proc_event), &hk::proc_event, (LPVOID*)(&hk::o_proc_event)) == MH_OK)
	{
		printf("Created ProcessEvent Hook.\n");
		MH_STATUS stat = MH_EnableHook(reinterpret_cast<LPVOID*>(globals::proc_event));
		printf("Status: %d\n", stat);
		printf("ProcessEvent Hook enabled\n");
	}
	else
	{
		printf("Failed to create ProcessEvent\n");
	}

	if (MH_CreateHook(reinterpret_cast<LPVOID*>(globals::newstring), &hk::eval_script, (LPVOID*)(&hk::o_eval_script)) == MH_OK)
	{
		MH_STATUS stat = MH_EnableHook(reinterpret_cast<LPVOID*>(globals::newstring));
		printf("Status: %d\n", stat);
		printf("NewString Hook enabled\n");
	}
	else
	{
		printf("Failed to hook NewString\n");
	}

	printf("Finding Dummy Device..\n");
	if (rd11.DummyDeviceGetPresent())
		printf("Dummy Device found\n");
	else {
		printf("Failed to locate dummy device... exiting\n");
		std::this_thread::sleep_for(std::chrono::milliseconds(5000));
		return UnloadHack(h_mod);
	}

	rd11.HookD3D();

	initialized_hooks = true;

	while (!ent_list_thread_gone)
	{
		g_menu.update_combo();
		std::this_thread::sleep_for(std::chrono::milliseconds(1000));
	}

	std::this_thread::sleep_for(std::chrono::milliseconds(1000));
	return UnloadHack(h_mod);
}

DWORD WINAPI EntityListThread(void* args)
{
	while (!initialized_hooks)
	{
		std::this_thread::sleep_for(std::chrono::milliseconds(1000));
	}

	while (!globals::unload)
	{
		g_esp.update();
		std::this_thread::sleep_for(std::chrono::milliseconds(1000));
	}

	ent_list_thread_gone = true;
	ExitThread(NULL);
	//FreeLibraryAndExitThread(h_mod, NULL);
	return 0;
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD reason, LPVOID lpReserved)
{
	switch (reason) {
		case DLL_PROCESS_ATTACH: {

			DisableThreadLibraryCalls(hModule);

			auto handle = CreateThread(0, 0, (LPTHREAD_START_ROUTINE)MainThread, hModule, 0, 0);
		
			if (handle)
				CloseHandle(handle);

			auto handle2 = CreateThread(0, 0, &EntityListThread, NULL, 0, 0);

			if (handle2)
				CloseHandle(handle2);
			break;
		}
	}

	return TRUE;
}