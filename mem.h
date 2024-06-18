#pragma once
#include "pch.h"

class c_mem
{
public:

	auto init()->BOOL;

	auto shutdown() -> void;

	auto find_pattern(const char* pattern, const char* mask)->uintptr_t;

	auto parse(std::string combo, char* pattern, char* mask) -> void;

	auto find_pattern(std::string input_pattern)->uintptr_t;

	auto find_pattern(std::string input_pattern, int extra, std::vector<int> offsets, bool relative)->uintptr_t;

	HANDLE proc_handle;
	uintptr_t exe_base = 0x0;
	uintptr_t exe_size = 0x0;
	HMODULE hmod_proc;
	
	uintptr_t offset_fps;
	uintptr_t offset_newstring;
	uintptr_t offset_procevent;

	bool threads_run = false;

	int threads_complete = 0;
private:

};

extern c_mem g_mem;