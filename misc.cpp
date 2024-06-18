#include "misc.h"
#include "globals.h"
#include "menu.h"

#include "SDK/KuroAnim_structs.hpp"
#include "custom_sdk.h"

#define M_PI 3.14159265358979323846F

c_misc g_misc;

auto c_misc::run() -> void {

	fps_hack();

	auto engine = SDK::UEngine::GetEngine();

	if (!engine) {
		return;
	}

	auto view_port = engine->GameViewport;

	if (!view_port) {
		return;
	}

	auto world = engine->GameViewport->World;

	if (!world) {
		return;
	}

	const auto game_instance = world->OwningGameInstance;

	if (!game_instance) {
		return;
	}

	const auto local_players = game_instance->LocalPlayers;

	if (!local_players.Num()) {
		return;
	}

	globals::local = local_players[0];

	if (!globals::local)
		return;

	globals::controller = globals::local->PlayerController;

	if (!globals::controller) {
		return;
	}

	auto character = globals::controller->Character;

	if (!character) {
		return;
	}

	auto local_pawn = globals::controller->K2_GetPawn();

	if (!local_pawn) {
		return;
	}

	auto camera_manager = globals::controller->PlayerCameraManager;

	if (globals::menu.pm_speedhack && globals::menu.pm_speedhackkeystate) {
		speed_hack(character);
	}
	else if (b_reset_speedhack) {

		b_reset_speedhack = false;
	}
	
	if (globals::menu.pm_flyhack && globals::menu.pm_flyhackkeystate)
		fly_hack(character);
	 else if (b_reset_fly) {
		character->CharacterMovement->MovementMode = SDK::EMovementMode::MOVE_Falling;
		b_reset_fly = false;
	 }
}

auto c_misc::fps_hack() -> void {
	if (old_fps != globals::menu.misc_max_fps) {
		auto game_data = (c_game_data*)g_mem.offset_fps;

		if (game_data) {
			auto frame_data = game_data->frame_data;

			if (frame_data)
				frame_data->fps = globals::menu.misc_max_fps;
		}
		old_fps = globals::menu.misc_max_fps;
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

	localplayer->CharacterMovement->MaxAcceleration = (1500.f * globals::menu.pm_speedhackamount);

	localplayer->CharacterMovement->MaxWalkSpeed = (370.f * globals::menu.pm_speedhackamount);

	localplayer->CharacterMovement->MaxFlySpeed = (600.f * globals::menu.pm_speedhackamount);

	localplayer->CharacterMovement->MaxSwimSpeed = (300.f * globals::menu.pm_speedhackamount);

	localplayer->CharacterMovement->MaxCustomMovementSpeed = (600.f * globals::menu.pm_speedhackamount);

	b_reset_speedhack = true;
}

auto c_misc::fly_hack(SDK::ACharacter* localplayer) -> void {
	localplayer->CharacterMovement->MovementMode = SDK::EMovementMode::MOVE_Flying;

	auto root = localplayer->RootComponent;

	if (!root)
		return;

	SDK::FVector sum = { };
	SDK::FRotator new_rot = { };

	float fly_speed = 600.f / 90.f;

	if (GetAsyncKeyState(VK_SHIFT)) {
		fly_speed *= 1.5;
	}

	auto camera_manager = globals::local->PlayerController->PlayerCameraManager;

	auto rotation = camera_manager->GetCameraRotation();

	/*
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

	*/
	
	if (GetAsyncKeyState(VK_LCONTROL)) // for extra control over our character...
		sum.Z -= fly_speed;
	else if (GetAsyncKeyState(VK_SPACE)) // don't go up if we are holding CTRL
		sum.Z += fly_speed;

	root->K2_AddRelativeLocation(sum, false, nullptr, false);

	b_reset_fly = true;
}