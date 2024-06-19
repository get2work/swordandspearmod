#include "esp.h"
#include "globals.h"
#include "SDK/CoreUObject_classes.hpp"
#include "SDK/Engine_classes.hpp"
#include "rD3D11.h"
#include "render.h"
#include <array>
#include "hooks.h"
#include <map>

c_esp g_esp;

auto c_esp::initialize() -> void {

}

auto c_esp::get_u32(SDK::FColor _color) -> ImU32
{
	return ((_color.A & 0xff) << 24) + ((_color.B & 0xff) << 16) + ((_color.G & 0xff) << 8)
		+ (_color.R & 0xff);
}

//ESP CRASH IN CITY
auto c_esp::update( ) -> void
{
	auto engine = SDK::UEngine::GetEngine();

	if (!engine) {
		reset_nums();
		return;
	}

	auto world = engine->GameViewport->World;

	if (!world) {
		reset_nums();
		return;
	}

	const auto game_instance = world->OwningGameInstance;

	if (!game_instance) {
		reset_nums();
		return;
	}

	const auto local_players = game_instance->LocalPlayers;

	if (!local_players.Num()) {
		reset_nums();
		return;
	}

	auto controller = local_players[0]->PlayerController;

	if (!controller) {
		reset_nums();
		return;
	}

	auto level = world->PersistentLevel;

	if (!level) {
		reset_nums();
		return;
	}

	auto local_pawn = controller->K2_GetPawn();

	if (!local_pawn) {
		reset_nums();
		return;
	}

	auto local_pos = local_pawn->K2_GetActorLocation();

	SDK::FVector2D screen_pos;

	auto s_item_num		= 0;
	auto s_creature_num = 0;

	for (int j = 0; j < level->Actors.Num() && (s_item_num + s_creature_num) < 100; j++) {

		if (!level->Actors.IsValidIndex(j))
			continue;

		auto actor = level->Actors[j];

		if (!actor)
			continue;

		auto root_comp = actor->RootComponent;

		if (!root_comp)
			continue;

		auto location = root_comp->K2_GetComponentLocation();
		const auto distance = (int)location.GetDistanceToInMeters(local_pos);

		if (distance > globals::menu.esp_draw_distance)
			continue;

		auto name = actor->GetFullName();
			
		if (name.find("BP_BaseItem_C") != std::string::npos) {
			root_comp->SetVisibility(true, true);

			if (controller->ProjectWorldLocationToScreen(location, &screen_pos, false)) {

				const auto bpname = actor->BlueprintTypeName.ToString();

				auto new_item = draw_item{};

				if (bpname.find("Collect") != std::string::npos) {
					if (!globals::menu.esp_item_collect)
						continue;

					new_item.color = get_u32(globals::menu.color_item_collect);
				}
				else if (bpname.find("Treasure") != std::string::npos) {
					if (!globals::menu.esp_item_treasure)
						continue;
					new_item.color = get_u32(globals::menu.color_item_treasure);
				}
				else if (bpname.find("Gameplay") != std::string::npos) {
					if (!globals::menu.esp_item_gameplay)
						continue;
					new_item.color = get_u32(globals::menu.color_item_gameplay);
				}
				else if (bpname.find("nimal") != std::string::npos) {
					if (!globals::menu.esp_item_animal)
						continue;
					new_item.color = get_u32(globals::menu.color_item_animal);
				}
				else if (bpname.find("SceneObj") != std::string::npos) {
					if (!globals::menu.esp_item_sceneobj)
						continue;
					new_item.color = get_u32(globals::menu.color_item_sceneobj);
				}
				else if (bpname.find("Teleport") != std::string::npos) {
					if (!globals::menu.esp_item_sceneobj)
						continue;
					new_item.color = get_u32(globals::menu.color_item_teleport);
				}
				else {
					new_item.color = get_u32(globals::menu.color_item_gameplay);
				}
					
				new_item.actor = actor;
				new_item.name = get_name(bpname);
				new_item.distance = std::to_string(distance);

				set_value(s_item_num, new_item);
				s_item_num++;
			}
		}
		else if (name.find("AIC") != std::string::npos && name.find("AIController") == std::string::npos) {
			if (controller->ProjectWorldLocationToScreen(location, &screen_pos, false)) {
				auto new_creature = draw_creature{};

				new_creature.actor = actor;
				new_creature.name = std::string("Creature");
				new_creature.distance = std::to_string(distance);

				set_value(s_creature_num, new_creature);
				s_creature_num++;
			}
		}
	}

	set_itemnum(s_item_num);
	set_creaturenum(s_creature_num);
}

auto c_esp::main() -> void
{
	auto s_item_num = get_itemnum();
	auto s_creature_num = get_creaturenum();

	if (!s_creature_num) {
		g_mem.counteratk_notifybegin = 0;
		g_mem.counteratk_notifyend = 0;
	}

	if (!s_item_num && !s_creature_num) {
		globals::bprocevent = false;
		return;
	}

	auto engine = SDK::UEngine::GetEngine();

	if (!engine) {
		globals::bprocevent = false;
		return;
	}

	auto world = engine->GameViewport->World;

	if (!world) {
		globals::bprocevent = false;
		return;
	}

	const auto game_instance = world->OwningGameInstance;

	if (!game_instance) {
		globals::bprocevent = false;
		return;
	}

	const auto local_players = game_instance->LocalPlayers;

	if (!local_players.Num()) {
		globals::bprocevent = false;
		return;
	}

	auto controller = globals::local->PlayerController;

	if (!controller) {
		globals::bprocevent = false;
		return;
	}

	auto level = world->PersistentLevel;

	if (!level) {
		globals::bprocevent = false;
		return;
	}

	auto local_pawn = controller->K2_GetPawn();

	if (!local_pawn) {
		globals::bprocevent = false;
		return;
	}

	SDK::FVector2D screen_pos;

	auto draw = ImGui::GetForegroundDrawList();

	const auto text_size = (float)globals::menu.esp_textsize;
	if (globals::menu.esp_item_enabled) {
		std::array<draw_item, 100>* s_item_array = NULL;

		this->lock(&s_item_array);

		//draw items
		for (int i = 0; i < s_item_num; i++) {
			const auto cur_item = s_item_array->at(i);

			if (!cur_item.actor)
				continue;

			auto root_comp = cur_item.actor->RootComponent;

			if (!root_comp)
				continue;

			auto location = root_comp->K2_GetComponentLocation();

			if (controller->ProjectWorldLocationToScreen(location, &screen_pos, false)) {

				if (globals::menu.esp_item_name)
					g_render.render_text(draw, cur_item.name, ImVec2(screen_pos.X, screen_pos.Y), text_size, cur_item.color);
				
				if (globals::menu.esp_item_dist)
					g_render.render_text(draw, cur_item.distance, ImVec2(screen_pos.X, screen_pos.Y - text_size), text_size, cur_item.color);
			}
		}

		this->unlock();
	}

	if (globals::menu.esp_critter_enabled) {

		const auto name_color = get_u32(globals::menu.color_critter_name);
		std::array<draw_creature, 100>* s_creature_array = NULL;

		this->lock(&s_creature_array);

		for (int i = 0; i < s_creature_num; i++) {
			const auto cur_creature = s_creature_array->at(i);

			if (!cur_creature.actor)
				continue;

			auto root_comp = cur_creature.actor->RootComponent;

			if (!root_comp)
				continue;

			auto location = root_comp->K2_GetComponentLocation();

			if (controller->ProjectWorldLocationToScreen(location, &screen_pos, false)) {

				if (globals::menu.esp_critter_name)
					g_render.render_text(draw, cur_creature.name, ImVec2(screen_pos.X, screen_pos.Y), text_size, name_color);

				if (globals::menu.esp_critter_dist)
					g_render.render_text(draw, cur_creature.distance, ImVec2(screen_pos.X, screen_pos.Y - text_size), text_size, name_color);
			}
		}
		this->unlock();
	}
	
	globals::bprocevent = globals::menu.pc_enable && s_creature_num;
}

auto c_esp::get_name(std::string key) -> std::string
{
	auto ret_val = item_names[key];

	if (ret_val.empty()) {
		ret_val = globals::custom_items[key];
	}

	return !ret_val.empty() ? ret_val : key;
}

auto c_esp::get_color(std::string name) -> ImU32 {
	if (name.find("Collect") != std::string::npos) {
		return get_u32(globals::menu.color_item_collect);
	}
	else if (name.find("Treasure") != std::string::npos) {
		return get_u32(globals::menu.color_item_treasure);
	}
	else if (name.find("Gameplay") != std::string::npos) {
		return get_u32(globals::menu.color_item_gameplay);
	}
	else if (name.find("nimal") != std::string::npos) {
		return get_u32(globals::menu.color_item_animal);
	}
	else if (name.find("SceneObj") != std::string::npos) {
		return get_u32(globals::menu.color_item_sceneobj);
	}
	else if (name.find("Teleport") != std::string::npos) {
		return get_u32(globals::menu.color_item_teleport);
	}

	return get_u32(globals::menu.color_item_gameplay);
}