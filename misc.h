#pragma once
#include "SDK/Engine_classes.hpp"

class c_misc
{
public:
	auto run() -> void;

	auto speed_hack(SDK::ACharacter* localplayer) -> void;

	auto fly_hack(SDK::ACharacter* localplayer) -> void;

private:
	bool b_reset_fly = false;
	bool b_reset_speedhack = false;
	int tick_count = false;
};

extern c_misc g_misc;