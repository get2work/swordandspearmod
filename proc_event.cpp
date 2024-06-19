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

auto hk_proc_event(const SDK::UObject* this_, SDK::UFunction* func, void* params) -> void*
{
	if (!globals::bprocevent || !func || !this_ || !params || !globals::local) {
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
		auto anim_name = c_params->Animation->GetFullName();

		//Echo attack
		auto echo_attack = anim_name.find("Vision") != std::string::npos;

		auto anim_is_atk = anim_name.find("Attack") != std::string::npos ||
			anim_name.find("Skill") != std::string::npos ||
			anim_name.find("Burst") != std::string::npos ||
			anim_name.find("Atatck") != std::string::npos;

		auto local_attack = mesh_comp == globals::local->PlayerController->Character->Mesh && anim_is_atk;

		if (echo_attack || (local_attack && anim_is_atk)) {
			if (globals::menu.pc_dmgmultenable) {
				for (int i = 1; i < globals::menu.pc_dmgmultnum; i++) {
					g_hk.o_proc_event(this_, func, params);
				}
			}
		} //enemy attacking
		else if (!local_attack && anim_is_atk && globals::menu.pc_godmode) {
			c_params->ReturnValue = false;
			return (void*)false;
		}
		return g_hk.o_proc_event(this_, func, params);
	}
	else if (cur_index == g_mem.counteratk_notifybegin && globals::menu.pc_godmode) {
		auto c_params = (SDK::Params::TsAnimNotifyStateCounterAttack_C_K2_NotifyBegin*)params;

		if (!c_params)
			return g_hk.o_proc_event(this_, func, params);

		c_params->ReturnValue = true;
		return (void*)true;
	}
	else if (cur_index == g_mem.counteratk_notifyend && globals::menu.pc_godmode) {
		//	globals::print("Caller: %s Function: %s\n", caller_name.c_str(), func_name.c_str());

		auto c_params = (SDK::Params::TsAnimNotifyStateCounterAttack_C_K2_NotifyEnd*)params;

		if (!c_params)
			return g_hk.o_proc_event(this_, func, params);

		c_params->ReturnValue = true;
		return (void*)true;
	}

	return g_hk.o_proc_event(this_, func, params);
}