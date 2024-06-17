#include "hooks.h"
#include "globals.h"
#include "SDK/Engine_classes.hpp"
#include "SDK/TsAnimNotifyReSkillEvent_classes.hpp"
#include "SDK/TsAnimNotifyReSkillEvent_parameters.hpp"
#include "SDK/TsAnimNotifyStateCounterAttack_classes.hpp"
#include "SDK/TsAnimNotifyStateCounterAttack_parameters.hpp"

void* hk::proc_event(const SDK::UObject* this_, SDK::UFunction* func, void* params)
{
	if (!globals::bprocevent || !func || !this_ || !params) {
		return o_proc_event(this_, func, params);
	}

	auto caller_name = this_->GetName();

	if (caller_name.find("CameraComponent") != std::string::npos) {
		const auto func_name = func->GetName();
		printf("Caller: %s Function: %s\n", caller_name.c_str(), func_name.c_str());
	}

	caller_name.pop_back();

	if (caller_name == "TsAnimNotifyReSkillEvent_C_") {

		const auto func_name = func->GetName();
		if (func_name == "K2_Notify") {
			auto c_params = (SDK::Params::TsAnimNotifyReSkillEvent_C_K2_Notify*)params;

			if (!c_params)
				return o_proc_event(this_, func, params);

			auto mesh_comp = c_params->MeshComp;
			auto anim_name = c_params->Animation->GetFullName();

			//Echo attack
			auto echo_attack = anim_name.find("Vision") != std::string::npos;
			auto anim_is_atk = anim_name.find("Attack") != std::string::npos ||
				anim_name.find("Skill") != std::string::npos ||
				anim_name.find("Burst") != std::string::npos ||
				anim_name.find("Atatck") != std::string::npos;

			auto local_attack = mesh_comp == globals::local->PlayerController->Character->Mesh && anim_is_atk;

			if (echo_attack || local_attack) {
				if (globals::menu.pc_dmgmultenable) {
					for (int i = 1; i < globals::menu.pc_dmgmultnum; i++) {
						o_proc_event(this_, func, params);
					}
				}
			} //enemy attacking
			else if (!local_attack && anim_is_atk && globals::menu.pc_godmode) {
				c_params->ReturnValue = false;
				return (void*)false;
			}
		}
		return o_proc_event(this_, func, params);
	}
	else if (globals::menu.pc_godmode && caller_name == "TsAnimNotifyStateCounterAttack_C_") {

		const auto func_name = func->GetName();

		if (func_name == "K2_NotifyBegin") {
		//printf("Caller: %s Function: %s\n", caller_name.c_str(), func_name.c_str());

			auto c_params = (SDK::Params::TsAnimNotifyStateCounterAttack_C_K2_NotifyBegin*)params;

			if (!c_params)
				return o_proc_event(this_, func, params);

			c_params->ReturnValue = true;
			return (void*)true;
		}
		else if (func_name == "K2_NotifyEnd") {
		//	printf("Caller: %s Function: %s\n", caller_name.c_str(), func_name.c_str());

			auto c_params = (SDK::Params::TsAnimNotifyStateCounterAttack_C_K2_NotifyEnd*)params;

			if (!c_params)
				return o_proc_event(this_, func, params);

			c_params->ReturnValue = true;
			return (void*)true;
		}
	}

	return o_proc_event(this_, func, params);
}