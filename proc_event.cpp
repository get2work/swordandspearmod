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

auto hk_proc_event(const SDK::UObject* this_, SDK::UFunction* func, void* params) -> void*
{
	if (!globals::bprocevent || !func || !this_ || !params || !globals::local) {
		return g_hk.o_proc_event(this_, func, params);
	}

	//set to NULL to find
	static int k2notify_reskill = NULL;
	static int k2notify_sendgameplay = NULL;
	static int k2notifybegin_counteratk = NULL;
	static int k2notifyend_counteratk = NULL;

	const auto cur_index = func->Index;

	if (!k2notify_reskill) {
		k2notify_reskill = SDK::StaticBPGeneratedClassImpl<"TsAnimNotifyReSkillEvent_C">()->GetFunction("TsAnimNotifyReSkillEvent_C", "K2_Notify")->Index;
		printf("Reskill index: %d\n", k2notify_reskill);
	}

	if (!k2notify_sendgameplay) {
		k2notify_sendgameplay = SDK::StaticBPGeneratedClassImpl<"TsAnimNotifySendGamePlayEvent_C">()->GetFunction("TsAnimNotifySendGamePlayEvent_C", "K2_Notify")->Index;
		printf("sendgameplay index: %d\n", k2notify_sendgameplay);
	}

	if (!k2notifybegin_counteratk || !k2notifyend_counteratk) {
		k2notifybegin_counteratk = SDK::StaticBPGeneratedClassImpl<"TsAnimNotifyStateCounterAttack_C">()->GetFunction("TsAnimNotifyStateCounterAttack_C", "K2_NotifyBegin")->Index;
		k2notifyend_counteratk = SDK::StaticBPGeneratedClassImpl<"TsAnimNotifyStateCounterAttack_C">()->GetFunction("TsAnimNotifyStateCounterAttack_C", "K2_NotifyEnd")->Index;
		printf("k2notifybegin_counteratk index: %d\n", k2notifybegin_counteratk);
		printf("k2notifyend_counteratk index: %d\n", k2notifyend_counteratk);
	}

	if (cur_index == k2notify_reskill || cur_index == k2notify_sendgameplay) {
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
	else if (cur_index == k2notifybegin_counteratk && globals::menu.pc_godmode) {
		auto c_params = (SDK::Params::TsAnimNotifyStateCounterAttack_C_K2_NotifyBegin*)params;

		if (!c_params)
			return g_hk.o_proc_event(this_, func, params);

		c_params->ReturnValue = true;
		return (void*)true;
	}
	else if (cur_index == k2notifyend_counteratk && globals::menu.pc_godmode) {
		//	printf("Caller: %s Function: %s\n", caller_name.c_str(), func_name.c_str());

		auto c_params = (SDK::Params::TsAnimNotifyStateCounterAttack_C_K2_NotifyEnd*)params;

		if (!c_params)
			return g_hk.o_proc_event(this_, func, params);

		c_params->ReturnValue = true;
		return (void*)true;
	}

	return g_hk.o_proc_event(this_, func, params);
}