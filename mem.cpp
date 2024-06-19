#include "pch.h"
#include "mem.h"
#include "globals.h"
#include "SDK/Engine_classes.hpp"

c_mem g_mem;

auto c_mem::init() -> BOOL 
{
	globals::print("----------------------------\n");
	globals::print("[+] Memory info\n");
	globals::print("----------------------------\n");

	proc_handle		= GetCurrentProcess( );
	hmod_proc		= GetModuleHandle(NULL);//current file
	exe_base		= (uintptr_t)hmod_proc;

	auto m_info = MODULEINFO{ 0 };

	//Get info on target module
	const auto& ret = GetModuleInformation(proc_handle, hmod_proc, &m_info, sizeof(MODULEINFO));

	if (ret) {
		//use module info to get search parameters for our scan
		exe_size = (uintptr_t)m_info.SizeOfImage;

		globals::print("Base of exe %p Size of exe %d\n", (void*)exe_base, (int)exe_size);
	}

	if (proc_handle)
		CloseHandle(proc_handle);

	if (hmod_proc)
		CloseHandle(hmod_proc);

	/*
	147CFE4E8
	*/

	globals::print("offset_gobjects: %p\n", (void*)(exe_base+SDK::Offsets::GObjects));
	globals::print("offset_world: %p\n", (void*)(exe_base + SDK::Offsets::GWorld));
	globals::print("offset_appendstring: %p\n", (void*)(exe_base + SDK::Offsets::AppendString));
	globals::print("offset_gnames: %p\n", (void*)(exe_base + SDK::Offsets::GNames));
	globals::print("waking pattern_scan threads..\n");
	threads_run = true;

	while (threads_complete < 3) {
		std::this_thread::sleep_for(std::chrono::milliseconds(50));
	}

	globals::print("offset_fps: %p\n", (void*)offset_fps);
	globals::print("offset_newstring: %p\n", (void*)offset_newstring);
	globals::print("offset_procevent: %p\n", (void*)offset_procevent);

	return ret;
}

auto c_mem::find_game_functions() -> bool {

	if (!globals::bprocevent)
		return false;

	if (!reskill_notify) {
		const auto reskill_class = SDK::StaticBPGeneratedClassImpl<"TsAnimNotifyReSkillEvent_C">();

		if (reskill_class) {
			const auto k2notify = reskill_class->GetFunction("TsAnimNotifyReSkillEvent_C", "K2_Notify");

			if (k2notify) {
				reskill_notify = k2notify->Index;
				globals::print("TsAnimNotifyReSkillEvent_C->K2_Notify index: %d\n", reskill_notify);
			}
			else {
				globals::print("TsAnimNotifyReSkillEvent_C->K2_Notify not found err\n");
				return false;
			}
		}
		else {
			globals::print("TsAnimNotifyReSkillEvent_C not found err\n");
			return false;
		}
	}

	if (!sendgameplay_notify) {

		const auto gameplay_class = SDK::StaticBPGeneratedClassImpl<"TsAnimNotifySendGamePlayEvent_C">();

		if (gameplay_class) {
			const auto k2notify = gameplay_class->GetFunction("TsAnimNotifySendGamePlayEvent_C", "K2_Notify");

			if (k2notify) {
				sendgameplay_notify = k2notify->Index;
				globals::print("TsAnimNotifySendGamePlayEvent_C->K2_Notify index: %d\n", sendgameplay_notify);
			}
			else {
				globals::print("TsAnimNotifySendGamePlayEvent_C->K2_Notify not found err\n");
				return false;
			}
		}
		else {
			globals::print("TsAnimNotifySendGamePlayEvent_C not found err\n");
			return false;
		}
	}

	if (!counteratk_notifybegin || !counteratk_notifyend) {
		const auto ca_class = SDK::StaticBPGeneratedClassImpl<"TsAnimNotifyStateCounterAttack_C">();

		if (ca_class) {
			const auto notify_begin = ca_class->GetFunction("TsAnimNotifyStateCounterAttack_C", "K2_NotifyBegin");

			if (notify_begin) {
				counteratk_notifybegin = notify_begin->Index;
				globals::print("TsAnimNotifyStateCounterAttack_C->K2_NotifyBegin index: %d\n", counteratk_notifybegin);
			}
			else {
				globals::print("TsAnimNotifyStateCounterAttack_C->K2_NotifyBegin not found err\n");
				return false;
			}

			const auto notify_end = ca_class->GetFunction("TsAnimNotifyStateCounterAttack_C", "K2_NotifyEnd");

			if (notify_end) {
				counteratk_notifyend = notify_end->Index;
				globals::print("TsAnimNotifyStateCounterAttack_C->K2_NotifyEnd index: %d\n", counteratk_notifyend);
			}
			else {
				globals::print("TsAnimNotifyStateCounterAttack_C->K2_NotifyEnd not found err\n");
				return false;
			}
		}
		else {
			globals::print("TsAnimNotifyStateCounterAttack_C not found err\n");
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
