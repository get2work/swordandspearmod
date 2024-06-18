#pragma once
#include "pch.h"
#include "imgui/imgui.h"
#include "SDK/Engine_classes.hpp"

enum class e_tab {
	PLAYER,
	ESP,
	WORLD,
	MISC
};

enum class e_subptab {
	COMBAT,
	MOVEMENT,
	ENEMIES
};

class c_menu
{
public:
	auto initialize() -> void;
	auto shutdown() -> void;

	auto on_devicelost() -> void;
	auto on_devicereset() -> void;

	auto render() -> void;

	auto call_popup() -> void;

	auto update_key(int keymode, bool* state, int k) -> void;

	auto update_key_states() -> void;

	auto toggle() -> void;

	auto is_visible() -> const bool { return _visible; }

	auto update_combo(bool force_update = false) -> void;

	inline auto get_u32(SDK::FColor _color) -> ImU32
	{
		return ((_color.A & 0xff) << 24) + ((_color.B & 0xff) << 16) + ((_color.G & 0xff) << 8)
			+ (_color.R & 0xff);
	}

private:
	auto setup_style() -> void;
	auto setup_colors() -> void;


	ImGuiStyle        _style;
	ImVec4			  background = ImVec4(0.02f, 0.f, 0.05f, 0.4f);
	ImVec4			  accent = ImVec4(0.f, 0.6f, 1.0f, 1.f);
	bool              _visible = true;
	bool old_menu_visible = false;
	bool _hidingcursor = false;

	std::vector<std::string> config_names;
	std::vector<std::string> item_ids;
	char cur_cfg_text[128];

	char cur_item_id[128];
	char cur_item_name[128];

	std::string cfg_popup_txt;
	int selected_item_idx = 0;
	size_t old_custom_item_size = 0;
	ImU32 color_black = get_u32(SDK::FColor(0, 0, 0, 255));
	ImU32 color_mouse_shadow = get_u32(SDK::FColor(0, 0, 0, 190));
};

extern c_menu g_menu;