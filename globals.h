#pragma once
#include "SDK/Engine_classes.hpp"
#include <imgui.h>
#include <array>
#include "pch.h"
#include "menu.h"

enum class e_esp {
	items,
	critters,
	custom
};

class c_globals {
public:
	SDK::UEngine* engine = nullptr;
	SDK::UGameViewportClient* view_port = nullptr;
	SDK::UWorld* world = nullptr;
	SDK::ULocalPlayer* local = nullptr;
	SDK::APlayerController* controller = nullptr;
	SDK::UGameInstance* game_instance = nullptr;
	SDK::UGameplayStatics* gameplay_statics = nullptr;
	SDK::APawn* local_pawn = nullptr;
	SDK::ACharacter* local_character = nullptr;

	bool unload = false;
	bool bprocevent = false;
	bool in_game = false;
	bool loaded_scripts = false;
	std::string username = "";
	std::string cur_config = "";

	std::unordered_map<std::string, std::string> custom_items;

	struct s_settings {
		// 
		// Player Combat
		// 
		bool pc_enable = true;
		bool pc_forcecrit = true;
		int pc_forcecritkey = 0;
		int pc_forcecritkeymode = 0;
		bool pc_forcecritkeystate = false;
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
		float pm_flyhackspeed = 1.f;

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
		bool world_gamedilation = false;
		bool world_gamedilationkeystate = false;
		int world_gamedilationkey = 0;
		int world_gamedilationkeymode = 0;
		float world_gamedilationamount = 1.f;
		//
		// MISC
		//
		int misc_config = 0;
		float misc_fov = 90.f;
		float misc_max_fps = 60.f;

		//
		// MENU
		//
		bool m_watermark = true;
		ImVec2 m_pos = ImVec2(100, 100);

		//
		// COLORS
		//
		SDK::FColor clr_m_accent = SDK::FColor(0, 150, 255, 255);
		SDK::FColor clr_item_collect = SDK::FColor(0, 255, 255, 255);
		SDK::FColor clr_item_treasure = SDK::FColor(0, 0, 255, 255);
		SDK::FColor clr_item_gameplay = SDK::FColor(255, 0, 255, 255);
		SDK::FColor clr_item_animal = SDK::FColor(255, 255, 0, 255);
		SDK::FColor clr_item_sceneobj = SDK::FColor(255, 255, 255, 255);
		SDK::FColor clr_item_teleport = SDK::FColor(255, 0, 150, 255);
		SDK::FColor clr_critter_name = SDK::FColor(255, 255, 255, 255);

	} menu;

	auto print(const char* format, ...) -> void
	{
		/*
		* 
		*/
		va_list argptr;
		va_start(argptr, format);

		char buffer[2048] = { NULL };
			
		vsprintf_s(buffer, format, argptr);

		va_end(argptr);

		g_menu.add_log(buffer);
	}

	ImVec2 menusize{700.f, 750.f};
};

extern c_globals g_globals;