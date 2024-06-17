#pragma once
#include "SDK/Engine_classes.hpp"
#include "imgui/imgui.h"
#include "pch.h"

enum class e_esp {
	items,
	critters,
	custom
};

namespace globals {
	inline SDK::UEngine* engine = nullptr;
	inline SDK::UWorld* world = nullptr;
	inline SDK::ULocalPlayer* local = nullptr;
	inline SDK::APlayerController* controller = nullptr;

	inline HWND h_wnd;
	inline bool unload = false;
	inline bool bprocevent = false;
	inline bool in_game = false;
	inline bool loaded_scripts = false;

	inline std::unordered_map<std::string, std::string> custom_items;

	inline uintptr_t proc_event = 0x0;
	inline uintptr_t base = 0x00;
	inline uintptr_t newstring_offset = 0x4CCCCC0;
	inline uintptr_t newstring = 0x00;

	inline void print(const char* text)
	{
	#ifdef _DEBUG
			printf(text);
	#endif
	}

	inline struct s_settings {
		// 
		// Player Combat
		// 
		bool pc_enable = true;
		bool pc_forcecrit = true;
		int pc_forcecritkey = 0;
		int pc_forcecritkeymode = 0;
		bool pc_nofalldmg = true;
		bool pc_godmode = true;
		bool pc_dmgmultenable = true;
		int pc_dmgmultnum = 5;

		// 
		// Player Movement
		// 
		bool pm_flyhack = true;
		bool pm_flyhackkeystate = false;
		int pm_flyhackkey = 0;
		int pm_flyhackkeymode = 1;

		bool pm_speedhack = true;
		bool pm_speedhackkeystate = false;
		int pm_speedhackkey = 0;
		int pm_speedhackkeymode = 1;
		float pm_speedhackamount = 1.f;

		//
		// ESP
		// 
		e_esp esp_subtab = e_esp::items;
		int esp_textsize = 14;
		int esp_draw_distance = 150;
		bool esp_item_enabled = true;
		bool esp_item_name = true;
		bool esp_item_dist = true;
		bool esp_item_gameplay = true;
		bool esp_item_collect = true;
		bool esp_item_treasure = true;
		bool esp_item_animal = true;
		bool esp_item_sceneobj = true;
		bool esp_item_teleport = true;

		bool esp_critter_enabled = true;
		bool esp_critter_name = true;
		bool esp_critter_dist = true;
		
		// 
		// WORLD
		//

		//
		// MISC
		//
		int misc_config = 0;
		float misc_fov = 90.f;
		float misc_max_fps = 60.f;

		//
		// COLORS
		//
		SDK::FColor color_menuaccent = SDK::FColor(0, 150, 255, 255);
		SDK::FColor color_item_collect = SDK::FColor(0, 255, 255, 255);
		SDK::FColor color_item_treasure = SDK::FColor(0, 0, 255, 255);
		SDK::FColor color_item_gameplay = SDK::FColor(255, 0, 255, 255);
		SDK::FColor color_item_animal = SDK::FColor(255, 255, 0, 255);
		SDK::FColor color_item_sceneobj = SDK::FColor(255, 255, 255, 255);
		SDK::FColor color_item_teleport = SDK::FColor(255, 0, 150, 255);
		SDK::FColor color_critter_name = SDK::FColor(255, 255, 255, 255);

	} menu;

	inline ImVec2 menusize{700.f, 750.f};
}