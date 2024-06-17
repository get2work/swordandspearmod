#pragma once
#include "pch.h"

namespace SDK {
	class UObject;
	class UFunction;
}

namespace hk {

	typedef void* (*fn_eval_script)(void*, void*, const char*, int, int);
	inline fn_eval_script o_eval_script;

	typedef void* (*fn_proc_event)(const SDK::UObject*, SDK::UFunction*, void*);
	inline fn_proc_event o_proc_event;

	extern auto eval_script(void* this_, void* Isolate, const char* data, int type, int length) -> void*;
	extern auto proc_event(const SDK::UObject* this_, SDK::UFunction* func, void* params) -> void*;
}