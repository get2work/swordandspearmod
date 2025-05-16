#include "misc.h"
#include "globals.h"
#include "menu.h"

#include "SDK/KuroAnim_structs.hpp"
#include "SDK/MovieScene_classes.hpp"
#define M_PI 3.14159265358979323846F

c_misc g_misc;

auto c_misc::run() -> bool {

	g_globals.engine = SDK::UEngine::GetEngine();

	if (!g_globals.engine) {
		return false;
	}

	g_globals.view_port = g_globals.engine->GameViewport;

	if (!g_globals.view_port) {
		return false;
	}

	g_globals.world = g_globals.view_port->World;

	if (!g_globals.world) {
		return false;
	}

	g_globals.game_instance = g_globals.world->OwningGameInstance;

	if (!g_globals.game_instance) {
		return false;
	}

	const auto local_players = g_globals.game_instance->LocalPlayers;

	if (!local_players.Num()) {
		return false;
	}

	g_globals.local = local_players[0];

	if (!g_globals.local)
		return false;

	g_globals.controller = g_globals.local->PlayerController;

	if (!g_globals.controller) {
		return false;
	}

	g_globals.local_character = g_globals.controller->Character;

	if (!g_globals.local_character) {
		return false;
	}

	g_globals.local_pawn = g_globals.controller->K2_GetPawn();

	if (!g_globals.local_pawn) {
		return false;
	}

	g_globals.gameplay_statics = SDK::UGameplayStatics::GetDefaultObj();

	if (!g_globals.gameplay_statics) {
		return false;
	}

	fps_hack();

	const auto& current_process_focused_window = GetForegroundWindow() == g_dx.window.hwnd;
	const auto& input_enabled = g_globals.controller->bShowMouseCursor;

	if (current_process_focused_window && g_globals.menu.world_gamedilation && g_globals.menu.world_gamedilationkeystate && (g_globals.gameplay_statics->IsGamePaused(g_globals.world) || input_enabled)) {
		g_globals.gameplay_statics->SetGlobalTimeDilation(g_globals.world, g_globals.menu.world_gamedilationamount);

		//press the letter F
        INPUT input;
        input.type = INPUT_KEYBOARD;
        input.ki.wVk = 'F';
        input.ki.dwFlags = 0;
        input.ki.time = 0;
        input.ki.dwExtraInfo = 0;
        SendInput(1, &input, sizeof(INPUT));
        input.ki.dwFlags = KEYEVENTF_KEYUP;
        SendInput(1, &input, sizeof(INPUT));
		b_reset_timedilation = true;

		//get UMovieSceneSequencePlayer
		//auto movieplayer_obj = SDK::UObject::FindObjectFast("MovieSceneSequencePlayer");

		//auto movieplayer = movieplayer_obj ? reinterpret_cast<SDK::UMovieSceneSequencePlayer*>(movieplayer_obj) : nullptr;
		
		//if (movieplayer) {
		//	movieplayer->PlaybackSettings.bHideHud = false;
			//movieplayer->PlaybackSettings.PlayRate = g_globals.menu.world_gamedilationamount;
		//}
	}
	else if (b_reset_timedilation) {
		g_globals.gameplay_statics->SetGlobalTimeDilation(g_globals.world, 1.f);

		//get UMovieSceneSequencePlayer
		//auto movieplayer_obj = SDK::UObject::FindObjectFast("MovieSceneSequencePlayer");

		//auto movieplayer = movieplayer_obj ? reinterpret_cast<SDK::UMovieSceneSequencePlayer*>(movieplayer_obj) : nullptr;

		//if (movieplayer) {
		//	movieplayer->PlaybackSettings.bHideHud = true;
			//movieplayer->PlaybackSettings.PlayRate = 1.f;
		//}

		b_reset_timedilation = false;
	}

	//walkable stupid floor shit
	//if (GetAsyncKeyState('V') && false) {
	//	g_globals.local_character->CharacterMovement->WalkableFloorAngle = 0.f;
	//	g_globals.local_character->CharacterMovement->WalkableFloorZ = 0.f;
	//} 

	auto camera_manager = g_globals.controller->PlayerCameraManager;

	if (g_globals.menu.pm_speedhack && g_globals.menu.pm_speedhackkeystate) {
		speed_hack(g_globals.local_character);
	}
	else if (b_reset_speedhack) {

		b_reset_speedhack = false;
	}
	
	if (g_globals.menu.pm_flyhack && g_globals.menu.pm_flyhackkeystate)
		fly_hack(g_globals.local_character);
	 else if (b_reset_fly) {

		g_globals.local_character->CharacterMovement->MovementMode = SDK::EMovementMode::MOVE_Falling;
		b_reset_fly = false;
	 }

	return true;
}

auto c_misc::fps_hack() -> void {
	if (!g_mem.offset_fps)
		return;

	if (old_fps != g_globals.menu.misc_max_fps) {
		*(float*)g_mem.offset_fps = g_globals.menu.misc_max_fps;
		old_fps = g_globals.menu.misc_max_fps;
	}
}

auto get_vector_forward(const SDK::FRotator& angles) -> SDK::FVector
{
	float sp, sy, cp, cy;
	float angle;

	angle = angles.Yaw * (M_PI / 180.0f);
	sy = sinf(angle);
	cy = cosf(angle);
	angle = -angles.Pitch * (M_PI / 180.0f);
	sp = sinf(angle);
	cp = cosf(angle);

	return { cp * cy, cp * sy, -sp };
}

/*
* Default values
	MaxAcceleration: 1500.000000
	MaxWalkSpeed: 370.000000
	MaxFlySpeed: 600.000000
	MaxSwimSpeed: 300.000000
	MaxCustomMovementSpeed: 600.000000
*/
auto c_misc::speed_hack(SDK::ACharacter* localplayer) -> void {

	localplayer->CharacterMovement->MaxAcceleration = (1500.f * g_globals.menu.pm_speedhackamount);

	localplayer->CharacterMovement->MaxWalkSpeed = (370.f * g_globals.menu.pm_speedhackamount);

	localplayer->CharacterMovement->MaxFlySpeed = (600.f * g_globals.menu.pm_speedhackamount);

	localplayer->CharacterMovement->MaxSwimSpeed = (300.f * g_globals.menu.pm_speedhackamount);

	localplayer->CharacterMovement->MaxCustomMovementSpeed = (600.f * g_globals.menu.pm_speedhackamount);

	b_reset_speedhack = true;
}

auto c_misc::fly_hack(SDK::ACharacter* plocal) -> void {
	plocal->CharacterMovement->MovementMode = SDK::EMovementMode::MOVE_Flying;

	auto root = plocal->RootComponent;

	if (!root)
		return;

	SDK::FVector sum = { };
	SDK::FRotator new_rot = { };

	float fly_speed = 2000.f * g_globals.menu.pm_flyhackspeed;

	if (GetAsyncKeyState(VK_SHIFT)) {
		fly_speed *= 1.5;
	}

	auto camera_manager = g_globals.local->PlayerController->PlayerCameraManager;

	auto rotation = camera_manager->GetCameraRotation();

	if (GetAsyncKeyState('W')) {

		sum += get_vector_forward(rotation) * fly_speed;
	}
	else if (GetAsyncKeyState('S')) {
		new_rot = { -rotation.Pitch,		   // when goind backwards, we need to flip the value here
					rotation.Yaw + 180.f, // + 180.f so we look behind us, 'S' is for going backwards after all...
					0.f	// roll is always zero
		};

		sum += get_vector_forward(new_rot) * fly_speed;
	}

	if (GetAsyncKeyState('D'))
	{
		new_rot = {
			0.f,							  // when going left or right we dont't want to move up or down
			rotation.Yaw + 90.f, // + 90.f so we look to the right, 'D' is for going right after all...
			0.f								  // roll is always zero
		};
		sum += get_vector_forward(new_rot) * fly_speed;
	}
	else if (GetAsyncKeyState('A')) // we dont want to move left if we are holding A
	{
		new_rot = {
			0.f,							   // when going left or right we dont't want to move up or down
			rotation.Yaw + 270.f, // + 270.f so we look to the left, 'A' is for going left after all...
			0.f								   // roll is always zero
		};
		sum += get_vector_forward(new_rot) * fly_speed;
	}

	if (GetAsyncKeyState(VK_LSHIFT)) // for extra control over our character...
		sum.Z -= fly_speed;
	else if (GetAsyncKeyState(VK_SPACE)) // don't go up if we are holding CTRL
		sum.Z += fly_speed;

	plocal->CharacterMovement->Velocity = sum;

	b_reset_fly = true;
}