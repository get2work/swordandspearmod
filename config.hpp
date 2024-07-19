#pragma once
#include "globals.h"
#include "pch.h"

class c_config {
public:
	inline auto create(std::string config_name) -> void {
		const auto& file_path = get_documents_folder() + "\\crksoftware\\configs\\" + config_name + ".xml";
		const auto path = std::filesystem::path(file_path);

		std::filesystem::create_directory(path);
	}

	inline auto save_items() -> bool {
		const auto& file_path = get_documents_folder() + "\\crksoftware\\items.xml";
		pugi::xml_document doc;

		auto item_node = doc.append_child("items");

		for (auto& item : g_globals.custom_items) {
			item_node.append_attribute(item.first.c_str()) = item.second.c_str();
		}

		const auto& result = doc.save_file(file_path.c_str());

		if (result)
			g_globals.print("saved items to: %s\n", file_path.c_str());
		else
			g_globals.print("failed saving items to: %s\n", file_path.c_str());

		return result;
	}

	inline auto load_items() -> bool {
		const auto& file_path = get_documents_folder() + "\\crksoftware\\items.xml";

		pugi::xml_document doc;
		const auto result = doc.load_file(file_path.c_str());

		if (result.status == pugi::xml_parse_status::status_ok) {

			auto item_node = doc.child("items");

			for (auto attr = item_node.first_attribute(); attr; attr = attr.next_attribute())
			{
				if (!g_globals.custom_items.contains(attr.name())) {
					g_globals.custom_items.insert(std::pair<std::string, std::string>(attr.name(), attr.value()));
				}
			}
			return true;
		}
		return false;
	}
	inline auto load_username() -> std::string {
		const auto& file_path = get_documents_folder() + "\\crksoftware\\loader.xml";

		pugi::xml_document doc;
		const auto result = doc.load_file(file_path.c_str());

		if (result.status == pugi::xml_parse_status::status_ok) {
			auto loader_node = doc.child("loader");
			get_val(&g_globals.cur_config, loader_node, "default_cfg");
			return loader_node.attribute("username").as_string();
		}
		return "";
	}
	inline auto update_default_cfg(const std::string& new_cfg) -> bool {
		const auto& file_path = get_documents_folder() + "\\crksoftware\\loader.xml";

		pugi::xml_document doc;
		const auto& result = doc.load_file(file_path.c_str());

		if (result.status == pugi::xml_parse_status::status_ok) {
			auto loader_node = doc.child("loader");

			//Update default_cfg attribute in loader_node

			if (!loader_node.attribute("default_cfg").set_value(new_cfg.c_str())) {
				loader_node.append_attribute("default_cfg") = new_cfg.c_str();
			}

			const auto& new_result = doc.save_file(file_path.c_str());

			if (new_result)
				g_globals.print("updated default cfg to: %s\n", file_path.c_str());
			else
				g_globals.print("failed updating default cfg to: %s\n", file_path.c_str());

			return new_result;
		}
		return false;
	}
	inline auto update(std::vector<std::string> * config_names) -> void {
		const auto& file_path = get_documents_folder() + "\\crksoftware\\configs\\";
		const auto path = std::filesystem::path(file_path);
		std::filesystem::create_directory(path.parent_path()); // create src folder

		config_names->clear();

		for (const auto& entry : std::filesystem::directory_iterator(file_path)) {
			auto cur_path = entry.path();

			if (StrCmpW(cur_path.extension().c_str(), L".xml") == 0) {
				auto str = utf8_encode(cur_path.filename());
				config_names->push_back(
					str.erase(str.find(".xml"), 5));
			}
		}
	}
	inline auto save(std::string file_name) -> bool
	{
		const auto& file_path = get_documents_folder() + "\\crksoftware\\configs\\" + file_name + ".xml";
		const auto path = std::filesystem::path(file_path);

		std::filesystem::create_directory(path.parent_path()); // create src folder

		pugi::xml_document doc;

		auto pc_node = doc.append_child("player_combat");
		pc_node.append_attribute("enable") = g_globals.menu.pc_enable;
		pc_node.append_attribute("dmg_mult_enable") = g_globals.menu.pc_dmgmultenable;
		pc_node.append_attribute("dmg_mult_number") = g_globals.menu.pc_dmgmultnum;
		pc_node.append_attribute("force_crit") = g_globals.menu.pc_forcecrit;
		pc_node.append_attribute("force_critkey") = g_globals.menu.pc_forcecritkey;
		pc_node.append_attribute("force_critkeymode") = g_globals.menu.pc_forcecritkeymode;
		pc_node.append_attribute("godmode") = g_globals.menu.pc_godmode;
		pc_node.append_attribute("no_falldmg") = g_globals.menu.pc_nofalldmg;

		auto pm_node = doc.append_child("player_movement");
		pm_node.append_attribute("flyhack") = g_globals.menu.pm_flyhack;
		pm_node.append_attribute("flyhackkey") = g_globals.menu.pm_flyhackkey;
		pm_node.append_attribute("flyhackkeymode") = g_globals.menu.pm_flyhackkeymode;
		pm_node.append_attribute("flyhackspeed") = g_globals.menu.pm_flyhackspeed;

		pm_node.append_attribute("speedhack") = g_globals.menu.pm_speedhack;
		pm_node.append_attribute("speedhackkey") = g_globals.menu.pm_speedhackkey;
		pm_node.append_attribute("speedhackkeymode") = g_globals.menu.pm_speedhackkeymode;
		pm_node.append_attribute("speedhackamount") = g_globals.menu.pm_speedhackamount;

		auto esp_node = doc.append_child("esp");
		esp_node.append_attribute("textsize") = g_globals.menu.esp_textsize;
		esp_node.append_attribute("draw_distance") = g_globals.menu.esp_draw_distance;

		esp_node.append_attribute("item_enabled") = g_globals.menu.esp_item_enabled;
		esp_node.append_attribute("item_name") = g_globals.menu.esp_item_name;
		esp_node.append_attribute("item_dist") = g_globals.menu.esp_item_dist;
		esp_node.append_attribute("item_animal") = g_globals.menu.esp_item_animal;
		esp_node.append_attribute("item_collect") = g_globals.menu.esp_item_collect;
		esp_node.append_attribute("item_gameplay") = g_globals.menu.esp_item_gameplay;
		esp_node.append_attribute("item_sceneobj") = g_globals.menu.esp_item_sceneobj;
		esp_node.append_attribute("item_teleport") = g_globals.menu.esp_item_teleport;
		esp_node.append_attribute("item_treasure") = g_globals.menu.esp_item_treasure;

		esp_node.append_attribute("critter_enabled") = g_globals.menu.esp_critter_enabled;
		esp_node.append_attribute("critter_name") = g_globals.menu.esp_critter_name;
		esp_node.append_attribute("critter_dist") = g_globals.menu.esp_critter_dist;

		auto misc_node = doc.append_child("misc");
		misc_node.append_attribute("fov") = g_globals.menu.misc_fov;
		misc_node.append_attribute("max_fps") = g_globals.menu.misc_max_fps;

		auto world_node = doc.append_child("world");
		world_node.append_attribute("gamedilation") = g_globals.menu.world_gamedilation;
		world_node.append_attribute("gamedilationkey") = g_globals.menu.world_gamedilationkey;
		world_node.append_attribute("gamedilationkeymode") = g_globals.menu.world_gamedilationkeymode;
		world_node.append_attribute("gamedilationamount") = g_globals.menu.world_gamedilationamount;

		auto color_node = doc.append_child("colors");
		color_node.append_attribute("menuaccent_r") = g_globals.menu.clr_m_accent.R;
		color_node.append_attribute("menuaccent_g") = g_globals.menu.clr_m_accent.G;
		color_node.append_attribute("menuaccent_b") = g_globals.menu.clr_m_accent.B;
		color_node.append_attribute("menuaccent_a") = g_globals.menu.clr_m_accent.A;

		color_node.append_attribute("item_collect_r") = g_globals.menu.clr_item_collect.R;
		color_node.append_attribute("item_collect_g") = g_globals.menu.clr_item_collect.G;
		color_node.append_attribute("item_collect_b") = g_globals.menu.clr_item_collect.B;
		color_node.append_attribute("item_collect_a") = g_globals.menu.clr_item_collect.A;

		color_node.append_attribute("item_treasure_r") = g_globals.menu.clr_item_treasure.R;
		color_node.append_attribute("item_treasure_g") = g_globals.menu.clr_item_treasure.G;
		color_node.append_attribute("item_treasure_b") = g_globals.menu.clr_item_treasure.B;
		color_node.append_attribute("item_treasure_a") = g_globals.menu.clr_item_treasure.A;

		color_node.append_attribute("item_gameplay_r") = g_globals.menu.clr_item_gameplay.R;
		color_node.append_attribute("item_gameplay_g") = g_globals.menu.clr_item_gameplay.G;
		color_node.append_attribute("item_gameplay_b") = g_globals.menu.clr_item_gameplay.B;
		color_node.append_attribute("item_gameplay_a") = g_globals.menu.clr_item_gameplay.A;

		color_node.append_attribute("item_animal_r") = g_globals.menu.clr_item_animal.R;
		color_node.append_attribute("item_animal_g") = g_globals.menu.clr_item_animal.G;
		color_node.append_attribute("item_animal_b") = g_globals.menu.clr_item_animal.B;
		color_node.append_attribute("item_animal_a") = g_globals.menu.clr_item_animal.A;

		color_node.append_attribute("item_sceneobj_r") = g_globals.menu.clr_item_sceneobj.R;
		color_node.append_attribute("item_sceneobj_g") = g_globals.menu.clr_item_sceneobj.G;
		color_node.append_attribute("item_sceneobj_b") = g_globals.menu.clr_item_sceneobj.B;
		color_node.append_attribute("item_sceneobj_a") = g_globals.menu.clr_item_sceneobj.A;

		color_node.append_attribute("item_teleport_r") = g_globals.menu.clr_item_teleport.R;
		color_node.append_attribute("item_teleport_g") = g_globals.menu.clr_item_teleport.G;
		color_node.append_attribute("item_teleport_b") = g_globals.menu.clr_item_teleport.B;
		color_node.append_attribute("item_teleport_a") = g_globals.menu.clr_item_teleport.A;

		color_node.append_attribute("critter_name_r") = g_globals.menu.clr_critter_name.R;
		color_node.append_attribute("critter_name_g") = g_globals.menu.clr_critter_name.G;
		color_node.append_attribute("critter_name_b") = g_globals.menu.clr_critter_name.B;
		color_node.append_attribute("critter_name_a") = g_globals.menu.clr_critter_name.A;

		const auto& result = doc.save_file(file_path.c_str());
		if (result)
			g_globals.print("saved config to: %s\n", file_path.c_str());
		else
			g_globals.print("failed saving config to: %s\n", file_path.c_str());

		return result;
	}
	inline auto load(std::string file_name) -> bool
	{
		const auto& file_path = get_documents_folder() + "\\crksoftware\\configs\\" + file_name + ".xml";
		pugi::xml_document doc;

		const auto result = doc.load_file(file_path.c_str());

		if (result.status == pugi::xml_parse_status::status_ok) {

			const auto& pc_node = doc.child("player_combat");
			get_val(&g_globals.menu.pc_enable,			pc_node, "enable");
			get_val(&g_globals.menu.pc_dmgmultenable,	pc_node, "dmg_mult_enable");
			get_val(&g_globals.menu.pc_dmgmultnum,		pc_node, "dmg_mult_number");
			get_val(&g_globals.menu.pc_forcecrit,		pc_node, "force_crit");
			get_val(&g_globals.menu.pc_forcecritkey,		pc_node, "force_critkey");
			get_val(&g_globals.menu.pc_forcecritkeymode, pc_node, "force_critkeymode");
			get_val(&g_globals.menu.pc_godmode,			pc_node, "godmode");
			get_val(&g_globals.menu.pc_nofalldmg,		pc_node, "no_falldmg");

			const auto& pm_node = doc.child("player_movement");
			get_val(&g_globals.menu.pm_flyhack,			pm_node, "flyhack");
			get_val(&g_globals.menu.pm_flyhackkey,		pm_node, "flyhackkey");
			get_val(&g_globals.menu.pm_flyhackkeymode,	pm_node, "flyhackkeymode");
			get_val(&g_globals.menu.pm_flyhackspeed,		pm_node, "flyhackspeed");
			get_val(&g_globals.menu.pm_speedhack,		pm_node, "speedhack");
			get_val(&g_globals.menu.pm_speedhackkey,		pm_node, "speedhackkey");
			get_val(&g_globals.menu.pm_speedhackkeymode, pm_node, "speedhackkeymode");
			get_val(&g_globals.menu.pm_speedhackamount,	pm_node, "speedhackamount");

			const auto& esp_node = doc.child("esp");
			get_val(&g_globals.menu.esp_textsize,		pm_node, "textsize");
			get_val(&g_globals.menu.esp_draw_distance,	pm_node, "draw_distance");

			get_val(&g_globals.menu.esp_item_enabled,	esp_node, "item_enabled");
			get_val(&g_globals.menu.esp_item_name,		esp_node, "item_name");
			get_val(&g_globals.menu.esp_item_dist,		esp_node, "item_dist");
			get_val(&g_globals.menu.esp_item_animal,		esp_node, "item_animal");
			get_val(&g_globals.menu.esp_item_collect,	esp_node, "item_collect");
			get_val(&g_globals.menu.esp_item_gameplay,	esp_node, "item_gameplay");
			get_val(&g_globals.menu.esp_item_sceneobj,	esp_node, "item_sceneobj");
			get_val(&g_globals.menu.esp_item_teleport,	esp_node, "item_teleport");
			get_val(&g_globals.menu.esp_item_treasure,	esp_node, "item_treasure");
			get_val(&g_globals.menu.esp_critter_enabled, esp_node, "critter_enabled");
			get_val(&g_globals.menu.esp_critter_name,	esp_node, "critter_name");
			get_val(&g_globals.menu.esp_critter_dist,	esp_node, "critter_dist");

			const auto& misc_node = doc.child("misc");
			get_val(&g_globals.menu.misc_fov,			misc_node, "fov");
			get_val(&g_globals.menu.misc_max_fps,		misc_node, "max_fps");

			const auto& world_node = doc.child("world");
			get_val(&g_globals.menu.world_gamedilation,	world_node, "gamedilation");
			get_val(&g_globals.menu.world_gamedilationkey, world_node, "gamedilationkey");
			get_val(&g_globals.menu.world_gamedilationkeymode, world_node, "gamedilationkeymode");
			get_val(&g_globals.menu.world_gamedilationamount, world_node, "gamedilationamount");

			const auto& color_node = doc.child("colors");
			get_val(&g_globals.menu.clr_m_accent.R,	color_node, "menuaccent_r");
			get_val(&g_globals.menu.clr_m_accent.G,	color_node, "menuaccent_g");
			get_val(&g_globals.menu.clr_m_accent.B,	color_node, "menuaccent_b");
			get_val(&g_globals.menu.clr_m_accent.A,	color_node, "menuaccent_a");

			get_val(&g_globals.menu.clr_item_collect.R, color_node, "item_collect_r");
			get_val(&g_globals.menu.clr_item_collect.G, color_node, "item_collect_g");
			get_val(&g_globals.menu.clr_item_collect.B, color_node, "item_collect_b");
			get_val(&g_globals.menu.clr_item_collect.A, color_node, "item_collect_a");

			get_val(&g_globals.menu.clr_item_treasure.R, color_node, "item_treasure_r");
			get_val(&g_globals.menu.clr_item_treasure.G, color_node, "item_treasure_g");
			get_val(&g_globals.menu.clr_item_treasure.B, color_node, "item_treasure_b");
			get_val(&g_globals.menu.clr_item_treasure.A, color_node, "item_treasure_a");

			get_val(&g_globals.menu.clr_item_gameplay.R, color_node, "item_gameplay_r");
			get_val(&g_globals.menu.clr_item_gameplay.G, color_node, "item_gameplay_g");
			get_val(&g_globals.menu.clr_item_gameplay.B, color_node, "item_gameplay_b");
			get_val(&g_globals.menu.clr_item_gameplay.A, color_node, "item_gameplay_a");

			get_val(&g_globals.menu.clr_item_animal.R, color_node, "item_animal_r");
			get_val(&g_globals.menu.clr_item_animal.G, color_node, "item_animal_g");
			get_val(&g_globals.menu.clr_item_animal.B, color_node, "item_animal_b");
			get_val(&g_globals.menu.clr_item_animal.A, color_node, "item_animal_a");

			get_val(&g_globals.menu.clr_item_sceneobj.R, color_node, "item_sceneobj_r");
			get_val(&g_globals.menu.clr_item_sceneobj.G, color_node, "item_sceneobj_g");
			get_val(&g_globals.menu.clr_item_sceneobj.B, color_node, "item_sceneobj_b");
			get_val(&g_globals.menu.clr_item_sceneobj.A, color_node, "item_sceneobj_a");
	
			get_val(&g_globals.menu.clr_item_teleport.R, color_node, "item_teleport_r");
			get_val(&g_globals.menu.clr_item_teleport.G, color_node, "item_teleport_g");
			get_val(&g_globals.menu.clr_item_teleport.B, color_node, "item_teleport_b");
			get_val(&g_globals.menu.clr_item_teleport.A, color_node, "item_teleport_a");

			get_val(&g_globals.menu.clr_critter_name.R, color_node, "critter_name_r");
			get_val(&g_globals.menu.clr_critter_name.G, color_node, "critter_name_g");
			get_val(&g_globals.menu.clr_critter_name.B, color_node, "critter_name_b");
			get_val(&g_globals.menu.clr_critter_name.A, color_node, "critter_name_a");
			
			g_globals.cur_config = file_name;
			g_globals.print("loaded cfg from: %s\n", file_path.c_str());
			return true;
		}
		g_globals.print("failed loading cfg from: %s\n", file_path.c_str());
		return false;
	}
	inline auto get_val(bool* dst, const pugi::xml_node node, const char* attribute_name) -> void {
		const auto& attribute = node.attribute(attribute_name);
		*dst = attribute.as_bool(*dst);
	}
	inline auto get_val(float* dst, const pugi::xml_node node, const char* attribute_name) -> void {
		const auto& attribute = node.attribute(attribute_name);
		*dst = attribute.as_float(*dst);
	}
	inline auto get_val(int* dst, const pugi::xml_node node, const char* attribute_name) -> void {
		const auto& attribute = node.attribute(attribute_name);
		*dst = attribute.as_int(*dst);
	}
	inline auto get_val(uint8_t* dst, const pugi::xml_node node, const char* attribute_name) -> void {
		const auto& attribute = node.attribute(attribute_name);
		*dst = attribute.as_int(*dst);
	}
	inline auto get_val(std::string* dst, const pugi::xml_node node, const char* attribute_name) -> void {
		const auto& attribute = node.attribute(attribute_name);
		*dst = attribute.as_string(dst->c_str());
	}
private:
	inline auto get_documents_folder() -> std::string
	{
		PWSTR path;

		SHGetKnownFolderPath(FOLDERID_Documents, KF_FLAG_DEFAULT, NULL, &path);
		std::wstring strpath(path);
		CoTaskMemFree(path);
		
		return utf8_encode(strpath);
	}

	// Convert a wide Unicode string to an UTF8 string
	std::string utf8_encode(const std::wstring& wstr)
	{
		if (wstr.empty()) return std::string();
		int size_needed = WideCharToMultiByte(CP_UTF8, 0, &wstr[0], (int)wstr.size(), NULL, 0, NULL, NULL);
		std::string strTo(size_needed, 0);
		WideCharToMultiByte(CP_UTF8, 0, &wstr[0], (int)wstr.size(), &strTo[0], size_needed, NULL, NULL);
		return strTo;
	}
};

extern c_config g_config;