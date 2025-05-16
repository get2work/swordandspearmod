#include "pch.h"
#include "hooks.h"
#include "MinHook.h"
#include "SDK/Engine_classes.hpp"
#include "directx.h"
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

c_globals g_globals;

bool initialized_hooks = false;
bool ent_list_thread_gone = false;

static auto __stdcall unload_hack(HMODULE h_mod) -> uint32_t {
    g_menu.shutdown();
    g_hk.unhook();
    g_mem.shutdown();

    _endthreadex(0);
    return 0;
}

int dismissed_threads = 0;

static auto __stdcall main_thread(void* args) -> uint32_t {

    auto h_mod = (HMODULE)args;

    if (!g_hk.hook()) {

        g_globals.print("[!] Failed to hook exiting\n");
        std::this_thread::sleep_for(std::chrono::milliseconds(5000));

        return unload_hack(h_mod);
    }

    initialized_hooks = true;

    while (dismissed_threads < 2) {
        g_menu.update_combo();
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    }

    return unload_hack(h_mod);
}

static auto __stdcall entlist_thread(void* args) -> uint32_t {
    while (!initialized_hooks) {
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    }

    while (!g_globals.unload) {
        g_esp.update();
        std::this_thread::sleep_for(std::chrono::milliseconds(750));
    }

    dismissed_threads++;
    _endthreadex(0);
    return 0;
}

static auto __stdcall mem_scan_thread_one(void* args) -> uint32_t {
    while (!g_mem.threads_run) {
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }

    //Address of signature = Client-Win64-Shipping.exe + 0x080BCD20
    //"E8 ? ? ? ? 00 00 00 48 ? 23 46 ? 00 00 00 F0 01 E9 0C"
    //   "E8 ? ? ? ? 00 00 00 48 ? 23 46 ? 00 00 00 F0 01 E6 0C"
        //    "E8 ? ? ? ? 00 00 00 48 ? 23 46 ? 00 00 00 F0 01 CA 0C"
    //
    g_mem.offset_fps = g_mem.find_pattern(uintptr_t(g_mem.exe_base + 0x080BCD20), 0, std::vector<int>{0});
    g_mem.threads_complete++;

    while (!g_globals.unload) {

        g_mem.find_game_functions();
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }

    dismissed_threads++;
    _endthreadex(0);
    return 0;
}

static auto __stdcall mem_scan_thread_two(void* args) -> uint32_t {
    while (!g_mem.threads_run) {
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }

    g_mem.offset_newstring = g_mem.find_pattern("48 89 ? ? ? 48 89 ? ? ? 56 57 41 ? 48 83 EC ? 8B 84 ? ? ? ? ? 45 8B");

    g_mem.threads_complete++;

    _endthreadex(0);
    return 0;
}

static auto __stdcall mem_scan_thread_three(void* args) -> uint32_t {
    while (!g_mem.threads_run) {
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }

    g_mem.offset_procevent = g_mem.find_pattern("40 ? 56 57 41 ? 41 ? 41 ? 41 ? 48 81 EC ? ? ? ? 48 8D ? ? ? 48 89 ? ? ? ? ? 48 8B ? ? ? ? ? 48 33 ? 48 89 ? ? ? ? ? 8B 41");

    g_mem.threads_complete++;

    _endthreadex(0);
    return 0;
}

auto __stdcall DllMain(HMODULE h_module, DWORD reason, LPVOID lp_reserved) -> int {
    switch (reason) {
        case DLL_PROCESS_ATTACH: {
            DisableThreadLibraryCalls(h_module);

            auto handle = (HANDLE)_beginthreadex(0, 0, &main_thread, h_module, 0, 0);

            if (handle)
                CloseHandle(handle);

            handle = (HANDLE)_beginthreadex(0, 0, &entlist_thread, h_module, 0, 0);

            if (handle)
                CloseHandle(handle);

            handle = (HANDLE)_beginthreadex(0, 0, &mem_scan_thread_one, h_module, 0, 0);

            if (handle)
                CloseHandle(handle);

            handle = (HANDLE)_beginthreadex(0, 0, &mem_scan_thread_two, h_module, 0, 0);

            if (handle)
                CloseHandle(handle);

            handle = (HANDLE)_beginthreadex(0, 0, &mem_scan_thread_three, h_module, 0, 0);

            if (handle)
                CloseHandle(handle);

            break;
        }
    }

    return 1;
}