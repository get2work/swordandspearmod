#include "hooks.h"
#include "SDK/Engine_classes.hpp"
#include "SDK/WwiseFileHandler_classes.hpp"
#include "globals.h"
#include "SDK/KuroUtility_Classes.hpp"
#include "SDK/Puerts_classes.hpp"
#include "SDK/PerfSight_classes.hpp"

void NewFunction(std::string scriptData)
{
	size_t pos = scriptData.find("ThinkingAnalyticsReporter{static Init(){");

	if (pos != std::string::npos) {
		scriptData.insert(pos + 40, "/*");
		scriptData.insert(pos + 340, "*/");
		scriptData.insert(pos + 10, "-");
		std::cout << "[$] Changed ThinkingAnalyticsReporter 1!" << std::endl;
	}

	pos = scriptData.find("cpp_1.FThinkingAnalyticsForPuerts.Track(e,r)");
	if (pos != std::string::npos) {
		scriptData.insert(pos, "/*");
		scriptData.insert(pos + 46, "*/");
		scriptData.insert(pos + 5, "-");
		std::cout << "[$] Changed ThinkingAnalyticsReporter 2!" << std::endl;
	}

	pos = scriptData.find(",ThinkingAnalyticsReporter.mfi=()=>");
	if (pos != std::string::npos) {
		scriptData.insert(pos, "/*");
		scriptData.insert(pos + 995, "*/");
		scriptData.insert(pos + 5, "-");
		std::cout << "[$] Changed ThinkingAnalyticsReporter 3!" << std::endl;
	}

	pos = scriptData.find("UE.KuroTencentCOSLibrary.SendLogToTencentCOS(e)");

	if (pos != std::string::npos) {
		scriptData.insert(pos, "/*");
		scriptData.insert(pos + 49, "*/");
		scriptData.insert(pos + 5, "-");
		std::cout << "[$] Changed LogUpload!" << std::endl;
	}

	pos = scriptData.find("""===e.event_id&&Log_1.Log.CheckError()&&Log_1.Log.Error(");

	if (pos != std::string::npos) {
		scriptData.insert(pos, "/*");
		scriptData.insert(pos + 1075, "*/");
		scriptData.insert(pos + 5, "-");
		std::cout << "[$] Changed LogReportController!" << std::endl;
	}

	pos = scriptData.find(",(o=new LogReportDefine_1.HangUpTimeLogData)");
	if (pos != std::string::npos) {
		scriptData.insert(pos, "),/*");
		scriptData.insert(pos + 133, "*/");
		scriptData.insert(pos + 5, "-");
		std::cout << "[$] Changed LogReportModel!" << std::endl;
	}

	pos = scriptData.find("var e;AntiCheatController.j9e()&&(e=AntiCheatModel_1.AntiCheatModel.GetBundleData(),LogReportController_1.LogReportController.LogReport(e))");

	if (pos != std::string::npos) {
		scriptData.replace(pos, std::string("var e;AntiCheatController.j9e()&&(e=AntiCheatModel_1.AntiCheatModel.GetBundleData(),LogReportController_1.LogReportController.LogReport(e))").length(),
			"/*var e;AntiCheatController.j9e()&&(e=AntiCheatModel_1.AntiCheatModel.GetBundleData(),LogReportController_1.LogReportController.LogReport(e))*/");
		std::cout << "[$] Changed AntiCheatController!" << std::endl;
	}

	pos = scriptData.find("ThirdPartySdkManager_1.ThirdPartySdkManager.SetUserInfoForTpSafe(e,t),");

	if (pos != std::string::npos) {
		scriptData.replace(pos, std::string("ThirdPartySdkManager_1.ThirdPartySdkManager.SetUserInfoForTpSafe(e,t),").length(), "/*ThirdPartySdkManager_1.ThirdPartySdkManager.SetUserInfoForTpSafe(e,t),*/");
		std::cout << "[$] Changed SetUserInfoForTpSafe!" << std::endl;
	}

	//ac fix

	//watermark
	pos = scriptData.find("WaterMaskView.Aqr=300");
	if (pos != std::string::npos) {

		scriptData.replace(pos,
			std::string("WaterMaskView.Aqr=300").length(),
			"WaterMaskView.Aqr=1500"
		);

		/*
					pos = scriptData.find("WaterMaskView.wqr=.09");

		scriptData.replace(pos,
			std::string("WaterMaskView.wqr=.09").length(),
			"WaterMaskView.wqr=1");

		pos = scriptData.find(
			"v=ModelManager_1.ModelManager.FunctionModel.PlayerId.toString()"
		);

		scriptData.replace(pos,
			std::string("v=ModelManager_1.ModelManager.FunctionModel.PlayerId.toString()").length(),
			"v=absence of a watermark bud"
		);

		*/

		std::cout << "[$] Changed WaterMaskController!" << std::endl;
	}

	/*
	pos = scriptData.find("
	
");
	if (pos != std::string::npos) {
		scriptData.replace(pos,
			std::string("ModelManager_1.ModelManager.FunctionModel.PlayerId.toString()").length(),
			"1111lManager_1.ModelManager.FunctionModel.PlayerId.toString()"
		);
		std::cout << "[$] Changed UidView!" << std::endl;
	}
	*/

	//u=Math.floor(_*a);return 0<u

	//pos = scriptData.find(R"(ResourceSystem_1=require("../../../Core/Resource/ResourceSystem"),TimerSystem_1=require("../../../Core/Timer/TimerSystem"),DataTableUtil_1=require("../../../Core/Utils/DataTableUtil"))");
	//if (pos != std::string::npos) {
	//	scriptData.replace(pos,
	//		  std::string(R"(ResourceSystem_1=require("../../../Core/Resource/ResourceSystem"),TimerSystem_1=require("../../../Core/Timer/TimerSystem"),DataTableUtil_1=require("../../../Core/Utils/DataTableUtil"))").length(),
	//		R"(ResourceSystem_1=require("../../../Core/Resource/ResourceSystem"),TimerSystem_1=require("../../../Core/Timer/TimerSystem"),BattleNetController_1=require("../../World/Controller/BattleNetController"),DataTableUtil_1=require("../../../Core/Utils/DataTableUtil"))");
	//	std::cout << "[$] included BattleNetController_1" << std::endl;
	//}

	//,this.Fsn())}OnTick(e){
	//pos = scriptData.find(",this.Fsn())}OnTick(e){");
	//if (pos != std::string::npos) {
	//	scriptData.replace(pos,
	//		std::string(",this.Fsn())}OnTick(e){").length(),
	//		",this.Fsn());BattleNetController_1.BattleNetController.RequestCaptureEntity(this.Entity.Id);this.ExecuteCapture();}OnTick(e){");
	//	std::cout << "[$] Added AutoAbsorb Echo" << std::endl;
	//}


	/*
	* 


			pos = scriptData.find("),this.Fsn())");
	if (pos != std::string::npos) {
		scriptData.insert(pos + 13, ";BattleNetController_1.BattleNetController.RequestCaptureEntity(this.Entity.Id);this.ExecuteCapture();");
		std::cout << "[$] Added AutoAbsorb!" << std::endl;
	}
	*/
}

auto run_custom_script() -> void {

	SDK::FString user_id = L"69420";
	SDK::UPerfSightHelper::SetUserId(user_id);
	/*
	* 
	UC::FString script_data = L"//Tester.js\n"
		"ModelManager_1 = require(\"../../Manager/ModelManager\");\n"
		"ModelManager_1.ModelManager.FunctionModel.SetPlayerId(69420);";

	SDK::FString script_path = L"..\\..\\..\\Client\\Content\\Aki\\JavaScript\\Game\\Module\\UidShow\\test.js";
	SDK::UKuroStaticLibrary::SaveStringToFile(script_data, script_path, false);
	SDK::UKismetStringLibrary* lib = SDK::UKismetStringLibrary::GetDefaultObj();
	SDK::UPuertsBlueprintLibrary* puert_lib = SDK::UPuertsBlueprintLibrary::GetDefaultObj();
	SDK::FName smodule = lib->Conv_StringToName(script_path);
	SDK::UGameInstance* game_instance = SDK::UWorld::GetWorld()->OwningGameInstance;
	puert_lib->StartShareJsEnv(smodule, game_instance);
	puert_lib->ExecuteModuleInSharedJsEnv(smodule);
	*/

}

auto hk_eval_script(void* this_, void* isolate, const char* data, int type, int length) -> void* {
	std::string script_data = data;

	if (script_data.find("Tester.js") != std::string::npos) {
		g_globals.print("[+] Loaded test file\n");
	}

	if (script_data.find("__esModule") != std::string::npos) {

		auto pos = script_data.find("ForceCritical:i");

		if (pos != std::string::npos) {
			script_data.replace(pos, std::string("ForceCritical:i").length(), "ForceCritical:!0");
			g_globals.print("[$] Changed ForceCritical!\n");
		}

		pos = script_data.find("StartCd(t,i=-1){var e=this.iZr.get(t);return!!e&&(e.StartCd(t,this.eZr,i),!0)}");

		if (pos != std::string::npos) {
			script_data.replace(pos, std::string("StartCd(t,i=-1){var e=this.iZr.get(t);return!!e&&(e.StartCd(t,this.eZr,i),!0)}").length(), "StartCd(t,i=-1){return true}");
			g_globals.print("[$] Changed Skill Cooldown!\n");
		}

		if (script_data.find("UidView.js") != std::string::npos) {
			//custom_script();
			//pos = script_data.find("let e=\"\";");

			if (pos != std::string::npos) {
				//script_data.insert(pos, "ModelManager_1.ModelManager.FunctionModel.SetPlayerId(69420);");
				//if (pos != std::string::npos) {
				//	script_data.replace(pos, std::string("ModelManager_1.ModelManager.FunctionModel.PlayerId.toString()").length(), "\"69420\"");
				//	g_globals.print("[$] Changed PlayerId!\n");
				//}
				//system("cls");
				//g_globals.print(script_data.c_str());
			}
		}

		pos = script_data.find("this.SkipFallInjure=!1");

		if (pos != std::string::npos) {
			script_data.replace(pos, std::string("this.SkipFallInjure=!1").length(), "this.SkipFallInjure=!0");
			g_globals.print("[$] Changed Skip Fall Injury!\n");
		}

		pos = script_data.find("exports.COOK_SEQUENCE_TIME_LENGTH=3e3");

		if (pos != std::string::npos) {
			script_data.replace(pos, std::string("exports.COOK_SEQUENCE_TIME_LENGTH=3e3").length(), "exports.COOK_SEQUENCE_TIME_LENGTH=100");
			g_globals.print("[$] Changed Cook Sequence time!\n");
		}
		g_globals.loaded_scripts = true;
	}

	return g_hk.o_eval_script(this_, isolate, script_data.c_str(), type, length);
}
