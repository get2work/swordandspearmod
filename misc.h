#pragma once
#include "SDK/Engine_classes.hpp"

class c_misc
{
public:
	auto run() -> bool;

	auto fps_hack() -> void;

	auto speed_hack(SDK::ACharacter* localplayer) -> void;

	auto fly_hack(SDK::ACharacter* localplayer) -> void;

	bool b_reset_fly = false;
private:

	bool b_reset_speedhack = false;
	bool b_reset_timedilation = false;
	int tick_count = false;
	float old_fps = -1.f;
};

extern c_misc g_misc;