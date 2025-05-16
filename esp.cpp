#include "esp.h"
#include "globals.h"
#include "SDK/CoreUObject_classes.hpp"
#include "SDK/Engine_classes.hpp"
#include "directx.h"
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

auto c_esp::update() -> void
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

	auto s_item_num = 0;
	auto s_creature_num = 0;

	#pragma loop(hint_parallel(0))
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
		const auto distance = static_cast<int>(location.GetDistanceToInMeters(local_pos));

		if (distance > g_globals.menu.esp_draw_distance)
			continue;

		auto name = actor->GetFullName();

		if (name.find("BP_BaseItem_C") != std::string::npos) {
			root_comp->SetVisibility(true, true);

			if (controller->ProjectWorldLocationToScreen(location, &screen_pos, false)) {
				const auto bpname = actor->BlueprintTypeName.ToString();

				auto new_item = draw_item{};

				if (bpname.find("Collect") != std::string::npos && g_globals.menu.esp_item_collect) {
					new_item.color = get_u32(g_globals.menu.clr_item_collect);
				}
				else if (bpname.find("Treasure") != std::string::npos && g_globals.menu.esp_item_treasure) {
					new_item.color = get_u32(g_globals.menu.clr_item_treasure);
				}
				else if (bpname.find("Gameplay") != std::string::npos && g_globals.menu.esp_item_gameplay) {
					new_item.color = get_u32(g_globals.menu.clr_item_gameplay);
				}
				else if (bpname.find("nimal") != std::string::npos && g_globals.menu.esp_item_animal) {
					new_item.color = get_u32(g_globals.menu.clr_item_animal);
				}
				else if (bpname.find("SceneObj") != std::string::npos && g_globals.menu.esp_item_sceneobj) {
					new_item.color = get_u32(g_globals.menu.clr_item_sceneobj);
				}
				else if (bpname.find("Teleport") != std::string::npos && g_globals.menu.esp_item_sceneobj) {
					new_item.color = get_u32(g_globals.menu.clr_item_teleport);
				}
				else {
					new_item.color = get_u32(g_globals.menu.clr_item_gameplay);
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
				new_creature.name = "Creature";
				new_creature.distance = std::to_string(distance);

				set_value(s_creature_num, new_creature);
				s_creature_num++;
			}
		}
		else if (g_globals.menu.world_gamedilation && actor->IsA(SDK::AMatineeActor::StaticClass()))
		{
			auto matineeActor = static_cast<SDK::AMatineeActor*>(actor);

			if (matineeActor && !matineeActor->bIsSkippable) {
				matineeActor->bIsSkippable = true;
				g_globals.print("[+] Skipped Matinee Actor\n");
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
		g_mem.reskill_notify = 0;
		g_mem.sendgameplay_notify = 0;
		g_mem.counteratk_notifybegin = 0;
		g_mem.counteratk_notifyend = 0;
	}

	if (!s_item_num && !s_creature_num) {
		g_globals.bprocevent = false;
		return;
	}

	if (!g_globals.in_game) {
		g_globals.bprocevent = false;
		return;
	}

	auto level = g_globals.world->PersistentLevel;

	if (!level) {
		g_globals.bprocevent = false;
		return;
	}

	if (g_globals.gameplay_statics->IsGamePaused(g_globals.world)) {
		g_globals.bprocevent = false;
		return;
	}

	SDK::FVector2D screen_pos;
	auto draw = ImGui::GetForegroundDrawList();
	const auto text_size = static_cast<float>(g_globals.menu.esp_textsize);

	if (g_globals.menu.esp_item_enabled) {
		std::array<draw_item, 100>* s_item_array = nullptr;

		if (this->lock(&s_item_array)) {

			#pragma loop(hint_parallel(0))
			for (int i = 0; i < s_item_num; i++) {
				const auto& cur_item = s_item_array->at(i);

				if (!cur_item.actor)
					continue;

					auto root_comp = cur_item.actor->RootComponent;

					if (!root_comp)
						continue;

				auto location = root_comp->K2_GetComponentLocation();

				if (g_globals.controller->ProjectWorldLocationToScreen(location, &screen_pos, false)) {
					if (g_globals.menu.esp_item_name)
						g_render.render_text(draw, cur_item.name, ImVec2(screen_pos.X, screen_pos.Y), text_size, cur_item.color);

					if (g_globals.menu.esp_item_dist)
						g_render.render_text(draw, cur_item.distance, ImVec2(screen_pos.X, screen_pos.Y - text_size), text_size, cur_item.color);
				}
			}

			this->unlock();
		}
	}

	if (g_globals.menu.esp_critter_enabled) {
		const auto name_color = get_u32(g_globals.menu.clr_critter_name);
		std::array<draw_creature, 100>* s_creature_array = nullptr;
		if (this->lock(&s_creature_array)) {

			#pragma loop(hint_parallel(0))
			for (int i = 0; i < s_creature_num; i++) {
				const auto& cur_creature = s_creature_array->at(i);

				if (!cur_creature.actor)
					continue;

				auto root_comp = cur_creature.actor->RootComponent;

				if (!root_comp)
					continue;

				auto location = root_comp->K2_GetComponentLocation();

				if (g_globals.controller->ProjectWorldLocationToScreen(location, &screen_pos, false)) {
					if (g_globals.menu.esp_critter_name)
						g_render.render_text(draw, cur_creature.name, ImVec2(screen_pos.X, screen_pos.Y), text_size, name_color);

					if (g_globals.menu.esp_critter_dist)
						g_render.render_text(draw, cur_creature.distance, ImVec2(screen_pos.X, screen_pos.Y - text_size), text_size, name_color);
				}
			}
			this->unlock();
		}
	}

	g_globals.bprocevent = g_globals.menu.pc_enable && s_creature_num;
}

auto c_esp::get_name(std::string key) -> std::string
{
	auto& ret_val = item_names[key];

	if (ret_val.empty()) {
		ret_val = g_globals.custom_items[key];
	}

	return !ret_val.empty() ? ret_val : key;
}

auto c_esp::get_color(std::string name) -> ImU32 {
	if (name.find("Collect") != std::string::npos) {
		return get_u32(g_globals.menu.clr_item_collect);
	}
	else if (name.find("Treasure") != std::string::npos) {
		return get_u32(g_globals.menu.clr_item_treasure);
	}
	else if (name.find("Gameplay") != std::string::npos) {
		return get_u32(g_globals.menu.clr_item_gameplay);
	}
	else if (name.find("nimal") != std::string::npos) {
		return get_u32(g_globals.menu.clr_item_animal);
	}
	else if (name.find("SceneObj") != std::string::npos) {
		return get_u32(g_globals.menu.clr_item_sceneobj);
	}
	else if (name.find("Teleport") != std::string::npos) {
		return get_u32(g_globals.menu.clr_item_teleport);
	}

	return get_u32(g_globals.menu.clr_item_gameplay);
}