#include "pch.h"
#include "mem.h"
#include "globals.h"
#include "SDK/Engine_classes.hpp"
#include "driver.hpp"

c_mem g_mem;

my_driver& driver()
{
	return my_driver::singleton();
}

auto c_mem::init() -> BOOL 
{
	g_globals.print("----------------------------\n");
	g_globals.print("[+] Memory info\n");
	g_globals.print("----------------------------\n");

	proc_handle		= GetCurrentProcess( );
	hmod_proc		= GetModuleHandle(NULL);//current file
	exe_base		= (uintptr_t)hmod_proc;

	auto m_info = MODULEINFO{ 0 };

	//Get info on target module
	const auto& ret = GetModuleInformation(proc_handle, hmod_proc, &m_info, sizeof(MODULEINFO));

	if (ret) {
		//use module info to get search parameters for our scan
		exe_size = (uintptr_t)m_info.SizeOfImage;

		g_globals.print("[+] Base of exe %p Size of exe %d\n", (void*)exe_base, (int)exe_size);
	}
	else {
		return print_error_and_exit("GetModuleInformation");
	}

	//g_hk.p_isbeingdebugged = (LPVOID)find_function(L"ntdll.dll", L"RtlIsDebuggerPresent");

	if (proc_handle)
		CloseHandle(proc_handle);

	if (hmod_proc)
		CloseHandle(hmod_proc);


	/*
	147CFE4E8
	*/

	g_globals.print("[+] Offset_gobjects: %p\n", (void*)(exe_base+SDK::Offsets::GObjects));
	g_globals.print("[+] Offset_world: %p\n", (void*)(exe_base + SDK::Offsets::GWorld));
	g_globals.print("[+] Offset_appendstring: %p\n", (void*)(exe_base + SDK::Offsets::AppendString));
	g_globals.print("[+] Offset_gnames: %p\n", (void*)(exe_base + SDK::Offsets::GNames));
	g_globals.print("[?] Starting pattern scan threads..\n");
	threads_run = true;

	while (threads_complete < 3) {
		std::this_thread::sleep_for(std::chrono::milliseconds(50));
	}

	g_globals.print("[+] Offset_fps: %p\n", (void*)offset_fps);
	g_globals.print("[+] Offset_newstring: %p\n", (void*)offset_newstring);
	g_globals.print("[+] Offset_procevent: %p\n", (void*)offset_procevent);

	return ret;
}

auto c_mem::find_game_functions() -> bool {

	auto p1 = std::chrono::system_clock::now();
	auto time = std::chrono::duration_cast<std::chrono::seconds>(p1.time_since_epoch()).count();
	
	if (time - last_checktime < 5) {
		return false;
	}

	last_checktime = time;

	if (!g_globals.bprocevent)
		return false;

	if (!reskill_notify) {
		const auto& reskill_class = SDK::StaticBPGeneratedClassImpl<"TsAnimNotifyReSkillEvent_C">();

		if (reskill_class) {
			const auto& k2notify = reskill_class->GetFunction("TsAnimNotifyReSkillEvent_C", "K2_Notify");

			if (k2notify) {
				reskill_notify = k2notify->Index;
				g_globals.print("[+] TsAnimNotifyReSkillEvent_C->K2_Notify index: %d\n", reskill_notify);
			}
			else {
				g_globals.print("[!] TsAnimNotifyReSkillEvent_C->K2_Notify not found err\n");
				return false;
			}
		}
		else {
			g_globals.print("[!] TsAnimNotifyReSkillEvent_C not found err\n");
			return false;
		}
	}

	if (!sendgameplay_notify) {

		const auto& gameplay_class = SDK::StaticBPGeneratedClassImpl<"TsAnimNotifySendGamePlayEvent_C">();

		if (gameplay_class) {
			const auto& k2notify = gameplay_class->GetFunction("TsAnimNotifySendGamePlayEvent_C", "K2_Notify");

			if (k2notify) {
				sendgameplay_notify = k2notify->Index;
				g_globals.print("[+] TsAnimNotifySendGamePlayEvent_C->K2_Notify index: %d\n", sendgameplay_notify);
			}
			else {
				g_globals.print("[!] TsAnimNotifySendGamePlayEvent_C->K2_Notify not found err\n");
				return false;
			}
		}
		else {
			g_globals.print("[!] TsAnimNotifySendGamePlayEvent_C not found err\n");
			return false;
		}
	}

	if (!counteratk_notifybegin || !counteratk_notifyend) {
		const auto& ca_class = SDK::StaticBPGeneratedClassImpl<"TsAnimNotifyStateCounterAttack_C">();

		if (ca_class) {
			const auto& notify_begin = ca_class->GetFunction("TsAnimNotifyStateCounterAttack_C", "K2_NotifyBegin");

			if (notify_begin) {
				counteratk_notifybegin = notify_begin->Index;
				g_globals.print("[+] TsAnimNotifyStateCounterAttack_C->K2_NotifyBegin index: %d\n", counteratk_notifybegin);
			}
			else {
				g_globals.print("[!] TsAnimNotifyStateCounterAttack_C->K2_NotifyBegin not found err\n");
				return false;
			}

			const auto notify_end = ca_class->GetFunction("TsAnimNotifyStateCounterAttack_C", "K2_NotifyEnd");

			if (notify_end) {
				counteratk_notifyend = notify_end->Index;
				g_globals.print("[+] TsAnimNotifyStateCounterAttack_C->K2_NotifyEnd index: %d\n", counteratk_notifyend);
			}
			else {
				g_globals.print("[!] TsAnimNotifyStateCounterAttack_C->K2_NotifyEnd not found err\n");
				return false;
			}
		}
		else {
			//Let's not scatre our users with an expected error message
			//g_globals.print("[!] TsAnimNotifyStateCounterAttack_C not found err\n");
			return false;
		}
	}
	return true;
}

auto c_mem::shutdown() -> void {

}

auto c_mem::find_pattern(const char* pattern, const char* mask) -> uintptr_t
{
	const auto& pattern_len = (uintptr_t)strlen(mask);

	//scan each address in our memory region for our pattern bytes
	for (uintptr_t i = 0; i < (exe_size - pattern_len); i++) {
		bool found = true;

		//check that subsequent bytes match our pattern
		for (uintptr_t j = 0; j < pattern_len; j++) {
			found &= mask[j] == '?' || pattern[j] == *(char*)(exe_base + i + j);
		}

		//if they do return address of modulebase + address at which we found our pattern
		if (found)
			return exe_base + i;
	}

	return NULL;
}

auto c_mem::parse(std::string combo, char* pattern, char* mask) -> void
{
	auto last_char = char(' ');
	auto j = unsigned int(NULL);

	for (unsigned int i = 0; i < combo.length(); i++) {

		if ((combo[i] == '?' || combo[i] == '*') && (last_char != '?' && last_char != '*')) {

			pattern[j] = mask[j] = '?';
			j++;

		}
		else if (isspace(last_char)) {

			pattern[j] = last_char = (char)strtol(&combo[i], 0, 16);
			mask[j] = 'x';
			j++;
		}
		last_char = combo[i];
	}
	pattern[j] = mask[j] = '\0';
}

auto c_mem::find_pattern(std::string input_pattern)-> uintptr_t {
	char pattern[100]{};
	char mask[100]{};

	parse(input_pattern, pattern, mask);

	return find_pattern(pattern, mask);
}

auto c_mem::find_pattern(std::string input_pattern, int extra, std::vector<int> offsets, bool relative) ->uintptr_t {
	//Scan for the pattern
	auto result = find_pattern(input_pattern);

	//first offset is relative to pattern location, different than FindDMAAddy, you must add offset first, then RPM
	if (!offsets.empty()) {
		for (auto o : offsets) {
			result = *(uintptr_t*)(result + o);
		}
	}

	//offset into the resulting address, if necessary
	if (extra) {
		result = result + extra;
	}

	//if a relative offset, get the relative offset
	if (relative) {
		result = result - exe_base;
	}

	return result;
}

auto c_mem::find_pattern(uintptr_t address, int extra, std::vector<int> offsets, bool relative) ->uintptr_t {
	//Scan for the pattern
	auto result = address;

	//first offset is relative to pattern location, different than FindDMAAddy, you must add offset first, then RPM
	if (!offsets.empty()) {
		for (auto o : offsets) {
			result = *(uintptr_t*)(result + o);
		}
	}

	//offset into the resulting address, if necessary
	if (extra) {
		result = result + extra;
	}

	//if a relative offset, get the relative offset
	if (relative) {
		result = result - exe_base;
	}

	return result;
}
	
int c_mem::print_error_and_exit(std::string fn_name) {
	g_globals.print("[!] %s failed! Error code : %#08x\n", fn_name.c_str(), uintptr_t(GetLastError()));
	system("pause");
	return NULL;
}

/**
 * Finds the address of a function in a specified module.
 *
 * @param modname The name of the module.
 * @param funcname The name of the function.
 * @return The address of the function if found, or NULL if not found.
 */
auto c_mem::find_function(const wchar_t* modname, const wchar_t* funcname) -> DWORD {
	auto base_buffer = uintptr_t(NULL);

	const auto& p_id = GetProcessId(proc_handle);

	// Snapshot all modules in the process
	const auto& h_snap = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, p_id);
	if (h_snap == INVALID_HANDLE_VALUE) {
		return print_error_and_exit("CreateToolhelp32Snapshot(export)");
	}

	// Declare a new module entry
	auto me_32 = MODULEENTRY32W{ 0 };
	me_32.dwSize = sizeof(me_32);

	// TRUE if the first entry of the module list has been copied to the buffer
	auto b_copied = Module32FirstW(h_snap, &me_32);

	while (b_copied) {
		// Found our module
		if (!_wcsicmp(me_32.szModule, std::wstring(modname).c_str())) {
			// Get the module base address
			const auto& mod_base = reinterpret_cast<DWORD_PTR>(me_32.modBaseAddr);

			auto dos_header = IMAGE_DOS_HEADER{ 0 };
			auto nt_headers = IMAGE_NT_HEADERS64{ 0 };

			// Read the image headers
			// Replace with driver read memory
			if (!driver().read_process_memory(p_id, reinterpret_cast<PVOID>(mod_base), &dos_header, sizeof(dos_header))
				|| dos_header.e_magic != IMAGE_DOS_SIGNATURE ||
				!driver().read_process_memory(p_id, reinterpret_cast<PVOID>(mod_base + dos_header.e_lfanew), &nt_headers, sizeof(nt_headers))
				|| nt_headers.Signature != IMAGE_NT_SIGNATURE) {
				CloseHandle(h_snap);
				return print_error_and_exit("ReadProcessMemory(export:dos_header)");
			}

			g_globals.print("Read the image headers\n");

			// Get the address and size of the image header
			const auto& export_base = nt_headers.OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].VirtualAddress;
			const auto& export_base_size = nt_headers.OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].Size;

			// Check if the export base or size is zero
			if (!export_base || !export_base_size) {
				CloseHandle(h_snap);
				return print_error_and_exit("nt_headers.OptionalHeader(export)");
			}


			g_globals.print("Export base valid\n");

			// Allocate memory for the export data
			const auto& export_data = reinterpret_cast<PIMAGE_EXPORT_DIRECTORY>(driver().allocate_process_memory(p_id, export_base_size, PAGE_READWRITE));

			if (!export_data) {
				CloseHandle(h_snap);
				return print_error_and_exit("VirtualAlloc(export:export_data)");
			}



			g_globals.print("Allocated memory\n");

			// Read the memory at base + export base into the export data
			if (!driver().read_process_memory(p_id, reinterpret_cast<PVOID>(mod_base + export_base), export_data, export_base_size)) {
				driver().free_process_memory(p_id, export_data);
				CloseHandle(h_snap);
				return print_error_and_exit("ReadProcessMemory(export:export_data)");
			}


			g_globals.print("Read memory at base into export data\n");

			// Calculate the address delta
			const auto& delta = reinterpret_cast<uint64_t>(export_data) - export_base;
			// Get the function name list
			const auto& name_table = reinterpret_cast<uint32_t*>(export_data->AddressOfNames + delta);
			// Get the name ordinal list
			const auto& ordinal_table = reinterpret_cast<uint16_t*>(export_data->AddressOfNameOrdinals + delta);
			// Get the function address list
			const auto& function_table = reinterpret_cast<uint32_t*>(export_data->AddressOfFunctions + delta);

			// Loop through the function names
			for (auto i = 0u; i < export_data->NumberOfNames; ++i) {
				// Get the function name
				const auto& current_function_name = std::wstring(reinterpret_cast<wchar_t*>(name_table[i] + delta));

				// Check if the current function name matches the target function name
				if (!_wcsicmp(current_function_name.c_str(), std::wstring(funcname).c_str())) {
					// Get the function information
					const auto& function_ordinal = ordinal_table[i];
					const auto& function_address = DWORD(mod_base + function_table[function_ordinal]);

					// Check if the function address is within the export base range
					if (function_address >= mod_base + export_base && function_address <= mod_base + export_base + export_base_size) {
						driver().free_process_memory(p_id, export_data);
						CloseHandle(h_snap);
						return print_error_and_exit("export_data(function_address)");
					}

					g_globals.print("Found function\n");

					// Free the allocated memory and close the handle
					driver().free_process_memory(p_id, export_data);
					CloseHandle(h_snap);
					return function_address;
				}
			}

			// Free the allocated memory and close the handle (if function not found)
			driver().free_process_memory(p_id, export_data);
			CloseHandle(h_snap);
			return NULL;
		}
		b_copied = Module32NextW(h_snap, &me_32);
	}

	// Close the handle (if module not found)
	CloseHandle(h_snap);
	return NULL;
}