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
#include "mem.h"

#include "SDK/KuroPuertsWrapper_classes.hpp"
#include "SDK/Puerts_classes.hpp"
#include "SDK/KuroUtility_classes.hpp"

FILE* fconsole;

bool initialized_hooks = false;
bool ent_list_thread_gone = false;

DWORD WINAPI UnloadHack(HMODULE h_mod) {

	g_menu.shutdown();

	g_hk.unhook();
	g_mem.shutdown();

#ifdef _DEBUG
	fclose(stdout);
	if (fconsole)
		fclose(fconsole);
	FreeConsole();
#endif // DEBUG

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

	printf("Finding Dummy Device..\n");
	if (rd11.DummyDeviceGetPresent())
		printf("Dummy Device found\n");
	else {
		printf("Failed to locate dummy device... exiting\n");
		std::this_thread::sleep_for(std::chrono::milliseconds(5000));
		return UnloadHack(h_mod);
	}

	if (!g_hk.hook()) {
		printf("Failed to hook exiting\n");
		std::this_thread::sleep_for(std::chrono::milliseconds(5000));
		return UnloadHack(h_mod);
	}

	initialized_hooks = true;

	while (!ent_list_thread_gone)
	{
		g_menu.update_combo();
		std::this_thread::sleep_for(std::chrono::milliseconds(1000));
	}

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
		std::this_thread::sleep_for(std::chrono::milliseconds(750));
	}

	ent_list_thread_gone = true;
	ExitThread(NULL);
	//FreeLibraryAndExitThread(h_mod, NULL);
	return 0;
}

DWORD WINAPI MemoryScanThreadOne(void* args)
{
	while (!g_mem.threads_run) {
		std::this_thread::sleep_for(std::chrono::milliseconds(50));
	}

	g_mem.offset_fps = g_mem.find_pattern("28 DF C5 0B");

	if (!g_mem.offset_fps)
		g_mem.offset_fps = g_mem.exe_base + 0x07F29F60;

	g_mem.threads_complete++;

	ExitThread(NULL);
	return 0;
}

DWORD WINAPI MemoryScanThreadTwo(void* args)
{
	while (!g_mem.threads_run) {
		std::this_thread::sleep_for(std::chrono::milliseconds(50));
	}

	g_mem.offset_newstring = g_mem.find_pattern("48 89 ? ? ? 48 89 ? ? ? 56 57 41 ? 48 83 EC ? 8B 84 ? ? ? ? ? 45 8B");

	g_mem.threads_complete++;

	ExitThread(NULL);
	return 0;
}

DWORD WINAPI MemoryScanThreadThree(void* args)
{
	while (!g_mem.threads_run) {
		std::this_thread::sleep_for(std::chrono::milliseconds(50));
	}

	g_mem.offset_procevent = g_mem.find_pattern("40 ? 56 57 41 ? 41 ? 41 ? 41 ? 48 81 EC ? ? ? ? 48 8D ? ? ? 48 89 ? ? ? ? ? 48 8B ? ? ? ? ? 48 33 ? 48 89 ? ? ? ? ? 8B 41");

	g_mem.threads_complete++;
	ExitThread(NULL);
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

			handle = CreateThread(0, 0, &EntityListThread, NULL, 0, 0);

			if (handle)
				CloseHandle(handle);

			handle = CreateThread(0, 0, &MemoryScanThreadOne, NULL, 0, 0);

			if (handle)
				CloseHandle(handle);

			handle = CreateThread(0, 0, &MemoryScanThreadTwo, NULL, 0, 0);

			if (handle)
				CloseHandle(handle);

			handle = CreateThread(0, 0, &MemoryScanThreadThree, NULL, 0, 0);

			if (handle)
				CloseHandle(handle);

			break;
		}
	}

	return TRUE;
}