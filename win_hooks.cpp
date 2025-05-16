#include "pch.h"
#include "mem.h"
#include "hooks.h"
#include "globals.h"


static auto is_anticheat_dll(const char* str) -> BOOL
{
    if (!str)
        return FALSE;

    const char* anticheat_dlls[] = {
        "ACE-Base64.dll",
        "ACE-SSC64.dll",
        "ACE-DRV64.dll",
        "ACE-DFS64.dll",
        "ACE-CSI64.dll",
        "ACE-ATS64.dll",
        "ACE-IDS64.dll",
        "ACE-Trace.dll",
        "ACE-Safe.dll",
        "SGuardAgent64.dll"
        "ace-trace.dll",
        "ACE-Tips64.dll",
    };

    for (const char* dll : anticheat_dlls) {
        if (strstr(str, dll)) {
            return TRUE;
        }
    }

    return FALSE;
}

static auto is_anticheat_dll(const wchar_t* str) -> BOOL
{
    if (!str)
        return FALSE;

    const wchar_t* anticheat_dlls[] = {
        L"ACE-Base64.dll",
        L"ACE-SSC64.dll",
        L"ACE-DRV64.dll",
        L"ACE-DFS64.dll",
        L"ACE-CSI64.dll",
        L"ACE-ATS64.dll",
        L"ACE-IDS64.dll",
        L"ACE-Trace.dll",
        L"ACE-Safe.dll",
        L"SGuardAgent64.dll",
        L"ace-trace.dll",
        L"ACE-Tips64.dll",
    };

    for (const wchar_t* dll : anticheat_dlls) {
        if (wcsstr(str, dll)) {
            return TRUE;
        }
    }

    return FALSE;
}

//Anticheat closes game
long WINAPI hk_ldr_load_dll(PWSTR search_path OPTIONAL, PULONG dll_characteristics OPTIONAL, PUNICODE_STRING dll_name, PVOID* base_address)
{
    if (is_anticheat_dll(dll_name->Buffer)) {
        g_globals.print("Blocked ACE DLL: %ws\n", dll_name->Buffer);
        return NULL;
    }

    auto status = g_hk.o_ldr_load_dll(search_path, dll_characteristics, dll_name, base_address);

    return status;
}

HMODULE WINAPI hk_load_librarya(LPCSTR lplib_filename)
{
	if (is_anticheat_dll(lplib_filename)) {
		g_globals.print("Blocked ACE DLL: %s\n", lplib_filename);
		return NULL;
	}

	return g_hk.o_load_librarya(lplib_filename);
}

HMODULE WINAPI hk_load_libraryw(LPCWSTR lplib_filename)
{
    if (is_anticheat_dll(lplib_filename)) {
        g_globals.print("Blocked ACE DLL: %ws\n", lplib_filename);
        return NULL;
    }

    return g_hk.o_load_libraryw(lplib_filename);
}

HMODULE WINAPI hk_loadlibraryexa(LPCSTR lpLibFileName, HANDLE hFile, DWORD dwFlags)
{
	if (is_anticheat_dll(lpLibFileName)) {
		g_globals.print("Blocked ACE DLL: %s\n", lpLibFileName);
		return NULL;
	}

	return g_hk.o_loadlibraryexa(lpLibFileName, hFile, dwFlags);
}


HMODULE WINAPI hk_loadlibraryexw(LPCWSTR lpLibFileName, HANDLE hFile, DWORD dwFlags)
{
    if (is_anticheat_dll(lpLibFileName)) {
        g_globals.print("Blocked ACE DLL: %ws\n", lpLibFileName);
        return NULL;
    }

    return g_hk.o_loadlibraryexw(lpLibFileName, hFile, dwFlags);
}

static BOOL is_anticheat_exe(const wchar_t* str)
{
    if (!str)
        return FALSE;

    const wchar_t* anticheat_exes[] = {
        L"TQMCenter_64.exe",
        L"ACE-Helper.exe",
        L"ACE-Service64.exe",
        L"ACE-Setup64.exe",
        L"ACE-Tray.exe",
        L"SGuard64.exe",
        L"SGuardSvc64.exe",
        L"SGuardUpdate64.exe"
    };

    for (const wchar_t* exe : anticheat_exes) {
        if (wcsstr(str, exe)) {
            return TRUE;
        }
    }

    return FALSE;
}

BOOL WINAPI hk_createprocessw(LPCWSTR lpApplicationName, LPWSTR lpCommandLine, LPSECURITY_ATTRIBUTES lpProcessAttributes, LPSECURITY_ATTRIBUTES lpThreadAttributes, BOOL bInheritHandles, DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory, LPSTARTUPINFOW lpStartupInfo, LPPROCESS_INFORMATION lpProcessInformation)
{

    if (is_anticheat_exe(lpApplicationName) || is_anticheat_exe(lpCommandLine) || (lpCommandLine && wcsstr(lpCommandLine, L"Client-Win64-Shipping.exe"))) {
        g_globals.print("BLOCKED ACE EXE: %ws\n", lpApplicationName);
       return TRUE;
    }

    auto status = g_hk.o_create_processw(lpApplicationName, lpCommandLine, lpProcessAttributes, lpThreadAttributes, bInheritHandles, dwCreationFlags, lpEnvironment, lpCurrentDirectory, lpStartupInfo, lpProcessInformation);

    return status;
}

DWORD WINAPI hk_get_proc_address(HMODULE hModule, LPCSTR lpProcName)
{
    wchar_t file_name[MAX_PATH] = { NULL };

    if (GetModuleFileNameW(hModule, file_name, MAX_PATH)) {
        if (is_anticheat_dll(file_name)) {
            auto initace = strstr(lpProcName, "InitAceClient");

            if (initace) {
                g_globals.print("Blocked InitAceClient:\n\t[-] ProcName: %s\n\t[-] FileName: %ws\n", lpProcName, file_name);
                return 1;
            }

            g_globals.print("Blocked ACE ProcAddress:\n\t[-] ProcName: %s\n\t[-] FileName: %ws\n", lpProcName, file_name);
            return NULL;
        }
    }

    return g_hk.o_get_proc_address(hModule, lpProcName);
}