#include "pch.h"
#include "render.h"

#include <mutex>

#include "globals.h"
#include "esp.h"
#include "SDK/Engine_classes.hpp"
#include "menu.h"
#include "fonts.h"

ImFont* g_font_default;
ImFont* g_font_cousine;
ImFont* g_font_second;
ImFont* g_font_retro;
ImFont* g_font_verdanabold;

ImDrawListSharedData _data;

std::mutex render_mutex;

c_render g_render;

#define M_PI 3.14159265358979323846

void c_render::initialize()
{
	draw_list = new ImDrawList(ImGui::GetDrawListSharedData());
	draw_list_act = new ImDrawList(ImGui::GetDrawListSharedData());
	draw_list_rendering = new ImDrawList(ImGui::GetDrawListSharedData());

	//g_globals.print("getting imgui fonts..\n");
	//get_fonts();

	g_menu.initialize();
}

void c_render::get_fonts() {

	// menu font
	g_font_cousine = ImGui::GetIO().Fonts->AddFontFromMemoryCompressedTTF(
		fonts::Cousine_compressed_data,
		fonts::Cousine_compressed_size,
		14.f);

	// esp font
	g_font_default = ImGui::GetIO().Fonts->AddFontFromMemoryCompressedTTF(
		fonts::Droid_compressed_data,
		fonts::Droid_compressed_size,
		18.f);


	// font for watermark; just example
	g_font_second = ImGui::GetIO().Fonts->AddFontFromMemoryCompressedTTF(
		fonts::Cousine_compressed_data,
		fonts::Cousine_compressed_size,
		18.f);

	//Retro font
	g_font_retro = ImGui::GetIO().Fonts->AddFontFromMemoryCompressedTTF(
		fonts::retro_compressed_data,
		fonts::retro_compressed_size,
		18.f);

	//Indicator font
	g_font_verdanabold = ImGui::GetIO().Fonts->AddFontFromMemoryCompressedTTF(
		fonts::verdanab_compressed_data,
		fonts::verdanab_compressed_size,
		30.f);
}

void c_render::clear_draw_list() {
	render_mutex.lock();
	//draw_list_act->_Clear();
	render_mutex.unlock();
}

void c_render::begin_scene() {
	g_globals.print("new scene\n");
	//draw_list->_Clear();
	draw_list->PushClipRectFullScreen();

	//draw here
	g_esp.main();

	render_mutex.lock();
	*draw_list_act = *draw_list;
	render_mutex.unlock();
}

ImDrawList* c_render::render_scene() {

	if (render_mutex.try_lock()) {
		*draw_list_rendering = *draw_list_act;
		render_mutex.unlock();
	}

	return draw_list_rendering;
}

float c_render::render_text(const std::string& text, ImVec2 pos, float size, SDK::FColor color, bool center, bool outline, ImFont* pFont)
{
	ImVec2 textSize = pFont->CalcTextSizeA(size, FLT_MAX, 0.0f, text.c_str());
	if (!pFont->ContainerAtlas) return 0.f;
	draw_list->PushTextureID(pFont->ContainerAtlas->TexID);

	if (center)
		pos.x -= textSize.x / 2.0f;

	if (outline) {
		draw_list->AddText(pFont, size, ImVec2(pos.x + 1, pos.y + 1), GetU32(SDK::FColor(0, 0, 0, color.A)), text.c_str());
		draw_list->AddText(pFont, size, ImVec2(pos.x - 1, pos.y - 1), GetU32(SDK::FColor(0, 0, 0, color.A)), text.c_str());
		draw_list->AddText(pFont, size, ImVec2(pos.x + 1, pos.y - 1), GetU32(SDK::FColor(0, 0, 0, color.A)), text.c_str());
		draw_list->AddText(pFont, size, ImVec2(pos.x - 1, pos.y + 1), GetU32(SDK::FColor(0, 0, 0, color.A)), text.c_str());
	}

	draw_list->AddText(pFont, size, pos, GetU32(color), text.c_str());

	draw_list->PopTextureID();

	return pos.y + textSize.y;
}

float c_render::render_text(ImDrawList* drawlist, const std::string text, ImVec2 pos, float size, ImU32 color, bool center, bool outline, ImFont* pFont)
{
	const auto chartext = text.c_str();
	ImVec2 textSize;
	if (pFont) {
		textSize = pFont->CalcTextSizeA(size, FLT_MAX, 0.0f, chartext);
		if (!pFont->ContainerAtlas)
			return 0.f;

		drawlist->PushTextureID(pFont->ContainerAtlas->TexID);

		if (center)
			pos.x -= textSize.x / 2.0f;
	}

	if (outline) {
		drawlist->AddText(pFont, size, ImVec2(pos.x + 1, pos.y + 1), black, chartext);
		drawlist->AddText(pFont, size, ImVec2(pos.x - 1, pos.y - 1), black, chartext);
		drawlist->AddText(pFont, size, ImVec2(pos.x + 1, pos.y - 1), black, chartext);
		drawlist->AddText(pFont, size, ImVec2(pos.x - 1, pos.y + 1), black, chartext);
	}

	drawlist->AddText(pFont, size, pos, color, chartext);

	if (pFont)
		drawlist->PopTextureID();

	return pos.y + textSize.y;
}

void c_render::render_circle3d(SDK::FVector position, float points, float radius, SDK::FColor color, SDK::APlayerController* controller)
{
	float step = (float)M_PI * 2.0f / points;

	for (float a = 0; a < (M_PI * 2.0f); a += step)
	{
		SDK::FVector start(radius * cosf(a) + position.X, radius * sinf(a) + position.Y, position.Z);
		SDK::FVector end(radius * cosf(a + step) + position.X, radius * sinf(a + step) + position.Y, position.Z);

		SDK::FVector2D start2d, end2d;
		if (!controller->ProjectWorldLocationToScreen(start, &start2d, false) || !controller->ProjectWorldLocationToScreen(end, &end2d, false))
			return;

		render_line(start2d.X, start2d.Y, end2d.X, end2d.Y, color);
	}
}
