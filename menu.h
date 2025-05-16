#pragma once
#include "pch.h"
#include <imgui.h>
#include <imgui_internal.h>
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

	auto draw_line(ImColor color) -> void;

	inline auto get_u32(SDK::FColor _color) -> ImU32
	{
		return ((_color.A & 0xff) << 24) + ((_color.B & 0xff) << 16) + ((_color.G & 0xff) << 8)
			+ (_color.R & 0xff);
	}

	auto draw_console() -> void;

	inline auto add_log(const std::string& log) -> void
	{
		if (m_logs.size() >= m_max_logs)
		{
			m_logs.erase(m_logs.begin());
		}
		m_logs.push_back(log);
	}

	inline auto clear_logs() -> void
	{
		m_logs.clear();
	}

	inline auto scroll_to_bottom() -> void
	{
		_scroll_to_bottom = true;
	}

	inline auto get_scroll_value() -> float
	{
		return fabsf(_scroll_value-_scroll_max);
	}

	inline auto initialized_imgui() const -> bool { return imgui_initialized; }

	inline auto imgui_setup_done() -> void { imgui_initialized = true; }

private:
	ImVec2 m_consolesize = ImVec2(400, 200);

	size_t m_max_logs = 160;
	char m_inputbuf[256] = { NULL };
	std::vector<std::string> m_logs;

	auto setup_style() -> void;
	auto setup_colors() -> void;

	ImGuiStyle        _style;
	ImVec4			  background = ImVec4(0.02f, 0.f, 0.05f, 0.7f);
	ImVec4			  accent = ImVec4(0.f, 0.6f, 1.0f, 1.f);

	ImFont* verdana_14 = nullptr;
	ImFont* verdanab_14 = nullptr;

	bool old_menu_visible = false;
	bool _hidingcursor = false;
	bool _visible = false;
	bool _scroll_to_bottom = true;
	float _scroll_value = 1.f;
	float _scroll_max = 1.f;
	bool _initialized_console = false;

	std::vector<std::string> config_names;
	std::vector<std::string> item_ids;
	char cur_cfg_text[128];

	char cur_item_id[128];
	char cur_item_name[128];

	bool imgui_initialized = false;

	std::string cfg_popup_txt;
	int selected_item_idx = 0;
	size_t old_custom_item_size = 0;
	ImU32 color_black = get_u32(SDK::FColor(0, 0, 0, 255));
	ImU32 color_mouse_shadow = get_u32(SDK::FColor(0, 0, 0, 190));
};

extern c_menu g_menu;