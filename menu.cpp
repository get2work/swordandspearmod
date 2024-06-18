#include "menu.h"
#define NOMINMAX

#include "SDK/CoreUObject_structs.hpp"
//#include "helpers/input.hpp"
#include "globals.h"
//#include "helpers/math.hpp"
#include "ui.h"
//#include "config.hpp"
#include <array>

#define IMGUI_DEFINE_MATH_OPERATORS
#include "imgui/imgui_internal.h"
#include "imgui/imgui_impl_dx11.h"
#include "imgui/imgui_impl_win32.h"
#include "render.h"
#include "config.hpp"

namespace ImGuiEx
{
	inline auto ColorEdit4(const char* label, SDK::FColor* v, ImVec2 WindowSize, bool show_alpha = true) -> bool
	{
		bool returnval = false;
		auto clr = ImVec4{
			v->R / 255.0f,
			v->G / 255.0f,
			v->B / 255.0f,
			v->A / 255.0f
		};
		ImGui::SameLine(WindowSize.x / 2 - 40);
		ImGui::PushItemWidth(30.f);
		ImGui::PushItemFlag(ImGuiColorEditFlags_AlphaBar, show_alpha);
		ImGui::PushItemFlag(ImGuiColorEditFlags_AlphaPreviewHalf, show_alpha);
		if (ImGui::ColorEdit4(label, &clr.x,
			ImGuiColorEditFlags_NoLabel
			| ImGuiColorEditFlags_NoInputs
			| ImGuiColorEditFlags_NoTooltip
			| ImGuiColorEditFlags_NoSidePreview)) {
			v->R = static_cast<unsigned char>(clr.x * 255.0f);
			v->G = static_cast<unsigned char>(clr.y * 255.0f);
			v->B = static_cast<unsigned char>(clr.z * 255.0f);
			v->A = static_cast<unsigned char>(clr.w * 255.0f);
			returnval = true;
		}
		ImGui::PopItemWidth();
		return returnval;
	}
	auto MultiSelect(const char* label, const char* items[], bool* selected, size_t arraysize) -> void
	{
		std::string preview = "";
		for (size_t i = 0; i < arraysize; i++) {
			if (selected[i])
				preview += preview.size() ? std::string(", ") + items[i] : items[i];
		}
		if (ImGui::BeginCombo(label, preview.c_str())) {
			for (size_t i = 0; i < arraysize; i++) {
				if (items[i] != nullptr)
					ImGui::Selectable(items[i], &(selected[i]), ImGuiSelectableFlags_DontClosePopups);
			}
			ImGui::EndCombo();
		}
	}
	auto Hotkey(const char* label, int* key, int* keymode, bool in_line, ImVec2 WindowSize) -> void
	{
		if (!in_line)
			ImGui::Text(label);

		ImGui::SameLine(WindowSize.x / 2 - 40);
		ImGui::Hotkey(label, key, keymode);
	}
}

c_menu g_menu;
c_config g_config;

auto c_menu::initialize() -> void
{
	setup_style();

	_visible = true;

	g_config.update(&config_names);
	g_config.load_items();
}

auto c_menu::shutdown() -> void
{
	if (globals::controller && _visible) {
		globals::controller->EnableInput(globals::controller);
		if (_hidingcursor)
			globals::controller->bShowMouseCursor = 1;
	}
	ImGui_ImplDX11_Shutdown();
	ImGui_ImplWin32_Shutdown();
	ImGui::DestroyContext();
}

auto c_menu::on_devicelost() -> void
{
	ImGui_ImplDX11_InvalidateDeviceObjects();
}

auto c_menu::on_devicereset() -> void
{
	ImGui_ImplDX11_CreateDeviceObjects();
}


auto btn_normal() -> void
{
	auto& style = ImGui::GetStyle();
	style.Colors[ImGuiCol_Button] = ImVec4(0.13f, 0.13f, 0.13f, 1.f);
	style.Colors[ImGuiCol_ButtonHovered] = ImVec4(0.13f, 0.13f, 0.13f, 1.f);
	style.Colors[ImGuiCol_ButtonActive] = ImVec4(0.13f, 0.13f, 0.13f, 1.f);
	style.Colors[ImGuiCol_Text] = ImVec4(0.78431372549f, 0.78431372549f, 0.78431372549f, 1.f);
}

void btn_active()
{
	auto& style = ImGui::GetStyle();
	style.Colors[ImGuiCol_Button] = ImVec4(0.13f, 0.13f, 0.13f, 1.f);
	style.Colors[ImGuiCol_ButtonHovered] = ImVec4(0.13f, 0.13f, 0.13f, 1.f);
	style.Colors[ImGuiCol_ButtonActive] = ImVec4(0.13f, 0.13f, 0.13f, 1.f);
	style.Colors[ImGuiCol_Text] = ImVec4(0.0f, 0.96f, 0.97f, 1.f);
}

void draw_line(ImColor color)
{
	ImVec2 p = ImGui::GetCursorScreenPos();
	ImGui::GetWindowDrawList()->AddRectFilledMultiColor(ImVec2(p.x - 5, p.y - 8), ImVec2(p.x + ImGui::GetWindowWidth() - 5, p.y - 5), color, color, color, color);
}

void c_menu::setup_style()
{
	auto& style = ImGui::GetStyle();

	style.WindowBorderSize = 1.f;
	ImGui::SetColorEditOptions(ImGuiColorEditFlags_HEX);
	style.FrameRounding = 1.f;
	style.FrameBorderSize = 1.f;
	style.WindowRounding = 1.f;
	style.WindowMinSize = ImVec2(500, 550);
	style.ChildRounding = 1.f;
	style.ScrollbarRounding = 1.f;
	style.AntiAliasedLines = 1.f;
	style.ScrollbarSize = 0.5;
	style.WindowTitleAlign = ImVec2(0.f, 0.5f);
}


void c_menu::toggle() {
	_visible = !_visible;
}

void c_menu::setup_colors() {
	auto& style = ImGui::GetStyle();
	style.Colors[ImGuiCol_Border] = accent;
	style.Colors[ImGuiCol_Text] = accent;
	style.Colors[ImGuiCol_SliderGrab] = accent;
	style.Colors[ImGuiCol_SliderGrabActive] = ImVec4(1.f, 1.f, 1.f, 1.f);;
	style.Colors[ImGuiCol_ScrollbarGrab] = accent;
	style.Colors[ImGuiCol_ScrollbarGrabActive] = accent;
	style.Colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(1.f, 1.f, 1.f, 1.f);
	style.Colors[ImGuiCol_Separator] = accent;
	style.Colors[ImGuiCol_SeparatorActive] = accent;
	style.Colors[ImGuiCol_SeparatorHovered] = accent;
	style.Colors[ImGuiCol_ResizeGrip] = ImVec4(0.f, 0.f, 0.f, 0.f);
	style.Colors[ImGuiCol_ResizeGripActive] = ImVec4(0.f, 0.f, 0.f, 0.f);
	style.Colors[ImGuiCol_ResizeGripHovered] = ImVec4(0.f, 0.f, 0.f, 0.f);
	style.Colors[ImGuiCol_CheckMark] = accent;
	style.Colors[ImGuiCol_WindowBg] = background;
	style.Colors[ImGuiCol_Header] = background;
	style.Colors[ImGuiCol_HeaderActive] = background;
	style.Colors[ImGuiCol_HeaderHovered] = background;
	style.Colors[ImGuiCol_NavHighlight] = ImVec4(1.f, 1.f, 1.f, 1.f);;
	style.Colors[ImGuiCol_FrameBg] = ImVec4(0.02f, 0.f, 0.05f, 1.f);
	style.Colors[ImGuiCol_FrameBgActive] = ImVec4(0.02f, 0.f, 0.05f, 1.f);
	style.Colors[ImGuiCol_FrameBgHovered] = ImVec4(0.02f, 0.f, 0.05f, 1.f);
	style.Colors[ImGuiCol_ScrollbarBg] = background;
	style.Colors[ImGuiCol_TitleBg] = background;
	style.Colors[ImGuiCol_TitleBgActive] = background;
	style.Colors[ImGuiCol_TitleBgCollapsed] = background;
	style.Colors[ImGuiCol_PopupBg] = ImVec4(0.02f, 0.f, 0.05f, 1.f);
	style.Colors[ImGuiCol_Button] = background;
	style.Colors[ImGuiCol_ButtonActive] = background;
	style.Colors[ImGuiCol_ModalWindowDimBg] = ImVec4(0.05f, 0.05f, 0.05f, 0.2f);
	//style.Colors[ImGuiCol_ModalWindowDimBg] = ImVec4(0.05f, 0.05f, 0.05f, 0.2f);
	style.Colors[ImGuiCol_ButtonHovered] = background;
}


void c_menu::render()
{
	if (globals::controller) {
		if (_visible != old_menu_visible) {
			if (_visible) {
				globals::controller->DisableInput(globals::controller);

				if (globals::controller->bShowMouseCursor) {
					_hidingcursor = true;
					globals::controller->bShowMouseCursor = 0;
				}
			}
			else {
				globals::controller->EnableInput(globals::controller);

				if (_hidingcursor) {
					globals::controller->bShowMouseCursor = 1;
				}
			}
			old_menu_visible = _visible;
		}
	}

	if (!_visible)
		return;

	ImGuiStyle& style = ImGui::GetStyle();
	static e_tab active_tab = e_tab::PLAYER;

	ImGui::SetNextWindowPos(ImVec2{ 300, 200 }, ImGuiCond_Once);
		
	SDK::FColor macolor = globals::menu.color_menuaccent;
	ImVec4 menucolor = ImVec4(macolor.R / 255.f, macolor.G / 255.f, macolor.B / 255.f, macolor.A / 255.f);
	accent = menucolor;
	setup_colors();

	ImGui::SetNextWindowSize(globals::menusize, ImGuiCond_Once);
	ImGui::SetNextWindowBgAlpha(0.7F);

	ImGui::Begin("crackhack - feel the crackpipe", &_visible, ImGuiWindowFlags_NoCollapse |
		ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoBringToFrontOnFocus);
	{
		//Draw the tabs
		draw_line(accent);
		ImVec2 window = ImGui::GetWindowSize();

		style.Colors[ImGuiCol_Text] = active_tab == e_tab::PLAYER ? accent : ImVec4(1.f, 1.f, 1.f, 1.f);
		if (ImGui::Button("Player", ImVec2(window.x / 4 - 10, window.y / 12))) active_tab = e_tab::PLAYER;
		ImGui::SameLine();

		style.Colors[ImGuiCol_Text] = active_tab == e_tab::ESP ? accent : ImVec4(1.f, 1.f, 1.f, 1.f);
		if (ImGui::Button("Visuals", ImVec2(window.x / 4 - 10, window.y / 12))) active_tab = e_tab::ESP;
		ImGui::SameLine();

		style.Colors[ImGuiCol_Text] = active_tab == e_tab::WORLD ? accent : ImVec4(1.f, 1.f, 1.f, 1.f);
		if (ImGui::Button("World", ImVec2(window.x / 4 - 10, window.y / 12))) active_tab = e_tab::WORLD;
		ImGui::SameLine();

		style.Colors[ImGuiCol_Text] = active_tab == e_tab::MISC ? accent : ImVec4(1.f, 1.f, 1.f, 1.f);
		if (ImGui::Button("Misc", ImVec2(window.x / 4 - 10, window.y / 12))) active_tab = e_tab::MISC;

		style.Colors[ImGuiCol_Text] = ImVec4(1.f, 1.f, 1.f, 1.f);

		ImGui::Spacing(); ImGui::Spacing();
		draw_line(accent);

		window.y = window.y * 11 / 12 - 50; //Compensate for the space taken up by tabs

		static int active_subtab = 0;
		//Inside the tabs
		switch (active_tab) {
		case e_tab::PLAYER:
			window.y -= 3;
			ImGui::BeginChild("Feature Selection", ImVec2(window.x - 16.f, window.y / 9.f), true);
			{
				style.Colors[ImGuiCol_Text] = active_subtab == 0 ? accent : ImVec4(1.f, 1.f, 1.f, 1.f);
				if (ImGui::Button("Combat", ImVec2((window.x - 16.0f) / 3.0f - 10.5f, window.y / 9.0f - 16.0f))) active_subtab = 0;
				ImGui::SameLine();

				style.Colors[ImGuiCol_Text] = active_subtab == 1 ? accent : ImVec4(1.f, 1.f, 1.f, 1.f);
				if (ImGui::Button("Movement", ImVec2((window.x - 16.f) / 3.f - 10.5f, window.y / 9.f - 16.f))) active_subtab = 1;
				ImGui::SameLine();

				style.Colors[ImGuiCol_Text] = active_subtab == 2 ? accent : ImVec4(1.f, 1.f, 1.f, 1.f);
				if (ImGui::Button("Enemies", ImVec2((window.x - 16.f) / 3.f - 10.5f, window.y / 9.f - 16.f))) active_subtab = 2;
			}
			ImGui::EndChild();
			window.y = window.y * 8 / 9;
			switch (active_subtab) {
			case (int)e_subptab::COMBAT:
				ImGui::BeginChild("Rage 1", ImVec2(window.x / 2 - 12, window.y), true);
				{
					if (!globals::loaded_scripts) {
						ImGui::Text("WARNING: Some features not loaded.");
						ImGui::Text("Return to game main menu and relog.");
					}

					ImGui::Checkbox("Enable##PlayerCombat", &globals::menu.pc_enable);
					if (globals::loaded_scripts)
						ImGui::Checkbox("Force critical hits", &globals::menu.pc_forcecrit);
					//ImGuiEx::Hotkey("##CritHitKey", &globals::menu.pc_forcecritkey, &globals::menu.pc_forcecritkeymode, true, window);
					ImGui::Checkbox("Damage multiplier", &globals::menu.pc_dmgmultenable);
					ImGui::SliderInt("##Hits", &globals::menu.pc_dmgmultnum, 1, 40);
				}
				ImGui::EndChild();
				ImGui::SameLine();
				ImGui::BeginChild("Rage 2", ImVec2(window.x / 2 - 12, window.y), true);
				{
					if (globals::loaded_scripts)
						ImGui::Checkbox("Disable fall damage", &globals::menu.pc_nofalldmg);
					ImGui::Checkbox("Godmode", &globals::menu.pc_godmode);
				}
				ImGui::EndChild();
				break;
			case (int)e_subptab::MOVEMENT:
				ImGui::BeginChild("movement1", ImVec2(window.x / 2 - 12, window.y), true);
				{
					ImGui::Checkbox("Fly hack", &globals::menu.pm_flyhack);
					ImGuiEx::Hotkey("##flyhackkey", &globals::menu.pm_flyhackkey, &globals::menu.pm_flyhackkeymode, true, window);
					//ImGui::Text("Fly speed");
					//ImGui::SliderFloat("##Fly hack speed", &globals::menu.pm_flyhackspeed, 0.5, 1.5f, "%.2fx");

					ImGui::Checkbox("Speed hack", &globals::menu.pm_speedhack);
					ImGuiEx::Hotkey("##speedhackkey", &globals::menu.pm_speedhackkey, &globals::menu.pm_speedhackkeymode, true, window);
					ImGui::SliderFloat("##Speed hack amount", &globals::menu.pm_speedhackamount, 0.5, 20.f, "%.2fx");
				}
				ImGui::EndChild();
				ImGui::SameLine();
				ImGui::BeginChild("movement2", ImVec2(window.x / 2 - 12, window.y), true);
				{

				}
				ImGui::EndChild();
				break;
			case (int)e_subptab::ENEMIES:
				ImGui::BeginChild("enemies1", ImVec2(window.x / 2 - 12, window.y), true);
				{

				}
				ImGui::EndChild();
				ImGui::SameLine();
				ImGui::BeginChild("enemies2", ImVec2(window.x / 2 - 12, window.y), true);
				{

				}
				ImGui::EndChild();
				break;
			}

			break;
		case e_tab::ESP:
			ImGui::BeginChild("Esp type selection", ImVec2(window.x - 16, window.y / 13), true);
			{
				style.Colors[ImGuiCol_Text] = globals::menu.esp_subtab == e_esp::items ? accent : ImVec4(1.f, 1.f, 1.f, 1.f);
				if (ImGui::Button("Items", ImVec2((window.x - 16.f) / 3.f - 11.f, window.y / 13.f - 16.f))) globals::menu.esp_subtab = e_esp::items;
				ImGui::SameLine();

				style.Colors[ImGuiCol_Text] = globals::menu.esp_subtab == e_esp::critters ? accent : ImVec4(1.f, 1.f, 1.f, 1.f);
				if (ImGui::Button("Critters", ImVec2((window.x - 16.f) / 3.f - 11.f, window.y / 13.f - 16.f))) globals::menu.esp_subtab = e_esp::critters;
				ImGui::SameLine();

				style.Colors[ImGuiCol_Text] = globals::menu.esp_subtab == e_esp::custom ? accent : ImVec4(1.f, 1.f, 1.f, 1.f);
				if (ImGui::Button("Custom esp", ImVec2((window.x - 16.f) / 3.f - 11.f, window.y / 13.f - 16.f))) globals::menu.esp_subtab = e_esp::custom;
				ImGui::SameLine();

				style.Colors[ImGuiCol_Text] = ImVec4(1.f, 1.f, 1.f, 1.f);
			}

			ImGui::EndChild();
			window.y = window.y * 12 / 13;
			ImGui::BeginChild("ESP 1", ImVec2(window.x / 2 - 12, window.y), true);
			{
				switch (globals::menu.esp_subtab)
				{
				case e_esp::items:
					ImGui::Text("Esp settings");
					ImGui::Separator();
					ImGui::Checkbox("Enabled##Itemesp", &globals::menu.esp_item_enabled);
					ImGui::Checkbox("Show name##Itemesp", &globals::menu.esp_item_name);
					ImGui::Checkbox("Show distance##Itemesp", &globals::menu.esp_item_dist);
					ImGui::Text("ESP text size");
					ImGui::SliderInt("##ESP text size", &globals::menu.esp_textsize, 12, 30, "%dpx");
					ImGui::Text("ESP draw distance");
					ImGui::SliderInt("##ESP draw distance", &globals::menu.esp_draw_distance, 50, 500, "%dm");
					break;
				case e_esp::critters:
					ImGui::Text("Esp settings");
					ImGui::Separator();
					ImGui::Checkbox("Enabled##Critteresp", &globals::menu.esp_critter_enabled);
					ImGui::Checkbox("Show name##Critteresp", &globals::menu.esp_critter_name);
					ImGuiEx::ColorEdit4("##CritterNameColor", &globals::menu.color_critter_name, window, true);
					ImGui::Checkbox("Show distance##Critteresp", &globals::menu.esp_critter_dist);
					break;
				case e_esp::custom:
					ImGui::Text("Item Codes");
					ImGui::Separator();
					ImGui::BeginListBox("##ItemCodes", ImVec2(window.x / 2.f - 28.f, window.y - 78.f));
					ImGui::Text("Select an item and enter its name");
					int item_idx = 0;
					for (auto& item : globals::custom_items) {
						if (ImGui::Selectable((std::to_string(item_idx+1) + ". " + item.first).c_str(), selected_item_idx == item_idx)) {
							selected_item_idx = item_idx;
						}
						item_idx++;
					}
					ImGui::EndListBox();

					if (ImGui::Button("Save item list", ImVec2(window.x / 2.f - 28.f, 35))) {
						const auto& result = g_config.save_items();

						cfg_popup_txt = result ? "Items saved!" : "Item list save failed!";

						ImGui::OpenPopup("ConfigurationSystem");
					}
					call_popup();
					break;
				}
			}
			ImGui::EndChild();
			ImGui::SameLine();
			ImGui::BeginChild("ESP 2", ImVec2(window.x / 2 - 12, window.y), true);
			{
				switch (globals::menu.esp_subtab)
				{
				case e_esp::items:
					ImGui::Text("Item Filtering");
					ImGui::Separator();
					ImGui::Checkbox("Collectables##Itemesp", &globals::menu.esp_item_collect);
					ImGuiEx::ColorEdit4("##ItemCollectColor", &globals::menu.color_item_collect, window, true);
					ImGui::Checkbox("Animals##Itemesp", &globals::menu.esp_item_animal);
					ImGuiEx::ColorEdit4("##ItemAnimalColor", &globals::menu.color_item_animal, window, true);
					ImGui::Checkbox("Gameplay items##Itemesp", &globals::menu.esp_item_gameplay);
					ImGuiEx::ColorEdit4("##ItemGameplayColor", &globals::menu.color_item_gameplay, window, true);
					ImGui::Checkbox("Scene objects##Itemesp", &globals::menu.esp_item_sceneobj);
					ImGuiEx::ColorEdit4("##ItemSceneobjColor", &globals::menu.color_item_sceneobj, window, true);
					ImGui::Checkbox("Teleports##Itemesp", &globals::menu.esp_item_teleport);
					ImGuiEx::ColorEdit4("##ItemTeleportColor", &globals::menu.color_item_teleport, window, true);
					ImGui::Checkbox("Treasure##Itemesp", &globals::menu.esp_item_treasure);
					ImGuiEx::ColorEdit4("##ItemTreasureColor", &globals::menu.color_item_treasure, window, true);

					break;
				case e_esp::critters:
					ImGui::Text("Item Filtering");
					ImGui::Separator();
					break;
				case e_esp::custom:
					ImGui::Text("Real item names");
					ImGui::Separator();
					ImGui::BeginListBox("##ItemNames", ImVec2(window.x/ 2.f - 28.f, window.y - 78.f));
					if (ImGui::InputText("##itemnameinput", cur_item_name, ARRAYSIZE(cur_item_name), ImGuiInputTextFlags_EnterReturnsTrue)) {
						auto key = item_ids[selected_item_idx];
						auto value = std::string(cur_item_name);

						if (!value.empty()) {
							if (globals::custom_items.contains(key)) {
								globals::custom_items[key] = value;
							}
						}
						memset(cur_item_name, 0, ARRAYSIZE(cur_item_name));
						update_combo();
						selected_item_idx = -1;
					}
					ImGui::SameLine();
					
					if (ImGui::Button("ENTER")) {
						auto key = item_ids[selected_item_idx];
						auto value = std::string(cur_item_name);

						if (!value.empty()) {
							if (globals::custom_items.contains(key)) {
								globals::custom_items[key] = value;
							}
						}
						memset(cur_item_name, 0, ARRAYSIZE(cur_item_name));
						update_combo();
						selected_item_idx = -1;
					}

					int item_idx = 1;
					for (auto& item : globals::custom_items) {
						ImGui::Text((std::to_string(item_idx)+ ". " + item.second).c_str());
							item_idx++;
					}
					ImGui::EndListBox();
					if (ImGui::Button("Load item list", ImVec2(window.x / 2.f - 28.f, 35))) {
						const auto& result = g_config.load_items();

						cfg_popup_txt = result ? "Items loaded!" : "Item list load failed!";

						ImGui::OpenPopup("ConfigurationSystem");
					}

					call_popup();
					break;
				}
			}
			ImGui::EndChild();
			break;
		case e_tab::WORLD:
			ImGui::BeginChild("WORLD 1", ImVec2(window.x / 2 - 12, (window.y * 3 / 5)), true);
			{
				ImGui::Text("Crack Vision");
				ImGui::Separator();
				
			}
			ImGui::EndChild();
			ImGui::SameLine();
			ImGui::BeginChild("WORLD 3", ImVec2(window.x / 2 - 12, (window.y * 3 / 5)), true);
			{
				ImGui::Text("Crack World");
				ImGui::Separator();
				
			}
			ImGui::EndChild();
			ImGui::BeginChild("WORLD 2", ImVec2(window.x / 2 - 12, (window.y * 2 / 5)), true);
			{
				ImGui::Text("Crack Models");
				ImGui::Separator();

			}
			ImGui::EndChild();
			ImGui::SameLine();
			ImGui::BeginChild("WORLD 4", ImVec2(window.x / 2 - 12, (window.y * 2 / 5)), true);
			{
				ImGui::Text("Crack Effects");
				ImGui::Separator();
			}
			ImGui::EndChild();
			break;
		case e_tab::MISC:
			window.y += 3;
			ImGui::BeginChild("MISC 1", ImVec2(window.x / 2 - 12, window.y), true);
			{
				ImGui::Text("Cracked-out Miscellaneous");
				ImGui::Separator();
				ImGui::Text("FOV");
				ImGui::SliderFloat("##FOV", &globals::menu.misc_fov, 0.f, 120.f, "%.f");
				ImGui::Text("Custom FPS");
				ImGui::SliderFloat("##Custom FPS", &globals::menu.misc_max_fps, 30.f, 360.f, "%.f");
			}
			ImGui::EndChild();
			ImGui::SameLine();
			ImGui::BeginChild("MISC 2", ImVec2(window.x / 2 - 12, window.y), true);
			{
				ImGui::Text("Cracked-out Settings");
				ImGui::Separator();
				ImGui::Text("Menu Accent");
				ImGuiEx::ColorEdit4("##MenuAccent", &globals::menu.color_menuaccent, window, true);
				ImGui::Text("Config");
				ImGui::PushItemWidth(window.x / 2 - 28);
				ImGui::InputText("Config name", cur_cfg_text, ARRAYSIZE(cur_cfg_text), ImGuiInputTextFlags_CharsNoBlank);
				if (ImGui::Button("Create Config", ImVec2(window.x / 2 - 28, 25))) {
					g_config.create(cur_cfg_text);
					config_names.push_back(std::string(cur_cfg_text));

					cfg_popup_txt = "Config created!";

					call_popup();
				}
				ImGui::Combo("##ConfigSelection", &globals::menu.misc_config, config_names);

				if (ImGui::Button("Save", ImVec2(window.x / 2 - 28, 25))) {
					g_config.save(config_names[globals::menu.misc_config]);

					const auto& result = g_config.save(config_names[globals::menu.misc_config]);
					cfg_popup_txt = result ? "Config saved!" : "Config save failed!";

					ImGui::OpenPopup("ConfigurationSystem");
				}

				if (ImGui::Button("Load", ImVec2(window.x / 2 - 28, 25))) {
					const auto& result = g_config.load(config_names[globals::menu.misc_config]);

					cfg_popup_txt = result ? "Config loaded!" : "Config save failed!";

					ImGui::OpenPopup("ConfigurationSystem");
				}

				call_popup();

				if (ImGui::Button("Update", ImVec2(window.x / 2 - 28, 25))) {
					g_config.update(&config_names);
				}
				if (ImGui::Button("Uninject", ImVec2(window.x / 2 - 28, 25)))
					globals::unload = true;
				ImGui::PopItemWidth();
			}
			ImGui::EndChild();
			break;
		}
	}
	ImGui::End();

	ImGui::RenderMouseCursor(ImGui::GetForegroundDrawList(), ImGui::GetMousePos(),
		1.f, ImGui::GetMouseCursor(),
		get_u32(globals::menu.color_menuaccent), color_black, color_mouse_shadow);
}

auto c_menu::call_popup() -> void {
	if (ImGui::BeginPopup("ConfigurationSystem")) {
		ImGui::Text("Configuration system");
		ImGui::Separator();
		ImGui::Spacing();
		ImGui::Indent();
		ImGui::Text(cfg_popup_txt.c_str());
		ImGui::Spacing();
		ImGui::EndPopup();
	}
}

auto c_menu::update_key(int keymode, bool* state, int k) -> void
{
	switch (keymode)
	{
	case 0:
		*state = true;
		break;
	case 1:
		*state = GetAsyncKeyState(k) ? true : false;
		break;
	case 2: {
		*state = GetKeyState(k) & 1 ? true : false;		
	}

		break;
	case 3:
		*state = GetAsyncKeyState(k) ? false : true;
		break;
	}
}

auto c_menu::update_key_states() -> void
{
	update_key(globals::menu.pm_flyhackkeymode, &globals::menu.pm_flyhackkeystate, globals::menu.pm_flyhackkey);
	update_key(globals::menu.pm_speedhackkeymode, &globals::menu.pm_speedhackkeystate, globals::menu.pm_speedhackkey);
}

auto c_menu::update_combo(bool force_update) -> void {
	if (globals::custom_items.size() == old_custom_item_size && !force_update)
		return;

	item_ids.clear();
	for (const auto& [key, value] : globals::custom_items) {
		if (value.empty())
			item_ids.push_back(key);
	}

	old_custom_item_size = globals::custom_items.size();
}