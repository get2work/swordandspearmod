#pragma once
// Created with ReClass.NET 1.2 by KN4CK3R

class c_frame_data
{
public:
	float fps; //0x0000
}; //Size: 0x0008

class c_game_data
{
public:
	class c_frame_data* frame_data; //0x0000
}; //Size: 0x004C