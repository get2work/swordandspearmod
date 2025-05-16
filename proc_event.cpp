#include "hooks.h"
#include "globals.h"
#include "SDK/Engine_classes.hpp"
#include "SDK/AnimNotifyEffect_classes.hpp"
#include "SDK/AnimNotifyEffect_parameters.hpp"
#include "SDK/TsAnimNotifyReSkillEvent_classes.hpp"
#include "SDK/TsAnimNotifyReSkillEvent_parameters.hpp"
#include "SDK/TsAnimNotifyStateCounterAttack_classes.hpp"
#include "SDK/TsAnimNotifyStateCounterAttack_parameters.hpp"
#include "SDK/Engine_parameters.hpp"
#include "mem.h"

static auto is_attack_string(const std::string& str) -> bool
{
	return str.find("Attack") != std::string::npos ||
		str.find("Skill") != std::string::npos ||
		str.find("Burst") != std::string::npos ||
		str.find("Atatck") != std::string::npos ||
		str.find("attack") != std::string::npos;
}

static auto is_uid_string(const std::string& str) -> bool
{
	return str.find("K2_DrawText") != std::string::npos;
}

auto hk_proc_event(const SDK::UObject* this_, SDK::UFunction* func, void* params) -> void*
{
	if (!g_globals.bprocevent || !func || !this_ || !params || !g_globals.local) {
		return g_hk.o_proc_event(this_, func, params);
	}

	const auto cur_index = func->Index;

	if (!cur_index) {
		return g_hk.o_proc_event(this_, func, params);
	}

	if (cur_index == g_mem.reskill_notify || cur_index == g_mem.sendgameplay_notify) {
		//const auto func_name = func->GetName();
		auto c_params = (SDK::Params::AnimNotifyEffect_C_K2_Notify*)params;

		if (!c_params)
			return g_hk.o_proc_event(this_, func, params);

		auto mesh_comp = c_params->MeshComp;

		const auto& animation = c_params->Animation;

		if (!animation)
			return g_hk.o_proc_event(this_, func, params);

		auto anim_name = animation->GetFullName();
		//Echo attack / Attack49/50_Montage=Feilan Beringle
		auto echo_attack = anim_name.find("Vision") != std::string::npos || anim_name.find("Attack49_Montage") != std::string::npos || anim_name.find("Attack50_Montage") != std::string::npos;

		auto anim_is_atk = is_attack_string(anim_name);

		auto local_attack = mesh_comp == g_globals.local_character->Mesh;

		if (echo_attack || (local_attack && anim_is_atk)) {
			if (g_globals.menu.pc_dmgmultenable) {
				//g_globals.print("[+] multiplying hits by: %d\n", g_globals.menu.pc_dmgmultnum);
				for (int i = 1; i < g_globals.menu.pc_dmgmultnum; i++) {
					g_hk.o_proc_event(this_, func, params);
				}
			}
		} //enemy attacking
		else if (!local_attack && anim_is_atk && g_globals.menu.pc_godmode) {
			//g_globals.print("[+] god mode: blocking hit: %s\n", anim_name.c_str());
			c_params->ReturnValue = false;
			return (void*)false;
		}
		g_globals.print("Anim name: %s\n", anim_name.c_str());
		return g_hk.o_proc_event(this_, func, params);
	}
	else if (cur_index == g_mem.counteratk_notifybegin && g_globals.menu.pc_godmode) {
		auto c_params = (SDK::Params::TsAnimNotifyStateCounterAttack_C_K2_NotifyBegin*)params;

		if (!c_params)
			return g_hk.o_proc_event(this_, func, params);

		c_params->ReturnValue = true;
		return (void*)true;
	}
	else if (cur_index == g_mem.counteratk_notifyend && g_globals.menu.pc_godmode) {
		auto c_params = (SDK::Params::TsAnimNotifyStateCounterAttack_C_K2_NotifyEnd*)params;

		if (!c_params)
			return g_hk.o_proc_event(this_, func, params);

		//g_globals.print("[+] god mode: blocking hit\n");
		c_params->ReturnValue = true;
		return (void*)true;
	}

	return g_hk.o_proc_event(this_, func, params);
}