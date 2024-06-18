#pragma once
#include "SDK/Engine_classes.hpp"
#include "pch.h"
#include <array>
#include "imgui/imgui.h"

struct draw_item {
	std::string name = "";
	std::string distance = "";
	SDK::AActor* actor = nullptr;
	ImU32 color = NULL;
};

struct draw_creature {
	std::string name = "";
	std::string distance = "";
	SDK::AActor* actor = nullptr;
};

struct render_text_data {
	std::string text = "";
	ImVec2 position;
	ImU32 Color;
};

class c_esp {
private:
	//critical data
	CRITICAL_SECTION _cs;
	std::array<draw_item, 100> item_array;
	std::array<draw_creature, 100> creature_array;
	int item_num = 0;
	int creature_num = 0;
	bool is_locked;
	
public:
	c_esp() {
		is_locked = false;
		InitializeCriticalSection(&_cs);
	}
	~c_esp()
	{
		DeleteCriticalSection(&_cs);
	}

	auto set_value(int index, draw_item data) -> bool
	{
		EnterCriticalSection(&_cs);
		item_array[index] = data;
		LeaveCriticalSection(&_cs);
		return true;
	}

	auto increase_item_num() -> void
	{
		EnterCriticalSection(&_cs);
		item_num++;
		LeaveCriticalSection(&_cs);
	}

	auto increase_creature_num() -> void
	{
		EnterCriticalSection(&_cs);
		creature_num++;
		LeaveCriticalSection(&_cs);
	}

	auto set_itemnum(int data) -> void
	{
		EnterCriticalSection(&_cs);
		item_num = data;
		LeaveCriticalSection(&_cs);
	}

	auto set_creaturenum(int data) -> void
	{
		EnterCriticalSection(&_cs);
		creature_num = data;
		LeaveCriticalSection(&_cs);
	}

	auto get_itemnum() -> int
	{
		int data = 0;
		EnterCriticalSection(&_cs);
		data = item_num;
		LeaveCriticalSection(&_cs);
		return data;
	}

	auto get_creaturenum() -> int
	{
		int data = 0;
		EnterCriticalSection(&_cs);
		data = creature_num;
		LeaveCriticalSection(&_cs);
		return data;
	}

	auto set_value(int index, draw_creature data) -> bool
	{
		EnterCriticalSection(&_cs);
		creature_array[index] = data;
		LeaveCriticalSection(&_cs);
		return true;
	}

	auto get_item_value(int index) -> draw_item
	{
		draw_item ret_val;
		EnterCriticalSection(&_cs);
		ret_val = item_array[index];
		LeaveCriticalSection(&_cs);
		return ret_val;
	}

	auto get_creature_value(int index) -> draw_creature
	{
		draw_creature ret_val;
		EnterCriticalSection(&_cs);
		ret_val = creature_array[index];
		LeaveCriticalSection(&_cs);
		return ret_val;
	}

	auto lock(std::array<draw_item, 100>** p_object) -> bool
	{
		EnterCriticalSection(&_cs);
		*p_object = &item_array;
		is_locked = true;
		return true;
	}

	auto lock(std::array<draw_creature, 100>** p_object) -> bool
	{
		EnterCriticalSection(&_cs);
		*p_object = &creature_array;
		is_locked = true;
		return true;
	}

	auto unlock() -> bool
	{
		if (is_locked == false)
			return false;

		is_locked = false;
		LeaveCriticalSection(&_cs);
		return true;
	}

	auto reset_nums() -> void {
		set_itemnum(0);
		set_creaturenum(0);
	}

	auto initialize() -> void;

	auto update() -> void;

	auto main() -> void;

	auto get_name(std::string input) -> std::string;
	auto get_color(std::string name) -> ImU32;
	auto get_u32(SDK::FColor _color) -> ImU32;
private:
	std::unordered_map<std::string, std::string> item_names =
	{
		{"Collect601", "Bird Egg"},
		{"Collect002", "Climbing Fig"},
		{"Collect111", "Caltrop"},
		{"Collect116", "Umbragricus"},
		{"Collect109", "Waterlamp"},
		{"Collect117", "Gemberry"},
		{"Collect101", "Pearl Leaf"},
		{"Collect102", "Dewvetch"},
		{"Collect113", "Dripsnail"},
		{"Collect504", "Floramber"},
		{"Collect115", "Cliffrecluse"},
		{"Collect503", "Indigoite"},
		{"Collect106", "Angelica"},
		{"Collect110", "Bunnywort"},
		{"Collect118", "Edodes"},
		{"Gameplay006", "Grapple"},
		{"animal016", "Phoenix Butterfly"},
		{"Collect107", "Lemongrass"},
		{"Collect105", "Perilla"},
		{"Collect501", "Scarletthorn"},
		{"Collect104", "Honeysuckle"},
		{"Collect108", "Erodorchid"},
		{"Collect004", "Terraspawn Fungus"},
		{"Animal020", "Golden-ringed Dragonfly"},
		{"Collect106", "Angelica"},
		{"Collect008", "Coriolus"},
		{"Collect105", "Perilla"},
		{"Collect110", "Bunnywort"},
		{"Collect119", "Gloom Slough"},
		{"Collect118", "Edodes"},
		{"Animal019", "Chrysopa"},
	};
};

extern c_esp g_esp;