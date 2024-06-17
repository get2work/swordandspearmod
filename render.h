#pragma once
#include <string>
#include <sstream>
#include <stdint.h>
#include "rD3D11.h"

#include "imgui/imgui.h"
#include "imgui/imgui_internal.h"
#include "imgui/imgui_impl_dx11.h"
#include "imgui/imgui_impl_win32.h"

#include "SDK/Engine_classes.hpp"

extern ImFont* g_font_cousine;
extern ImFont* g_font_default;
extern ImFont* g_font_second;
extern ImFont* g_font_retro;
extern ImFont* g_font_verdanabold;


class Vector;

class c_render {

private:
	ImDrawList* draw_list_act;
	ImDrawList* draw_list_rendering;
	ImDrawList* draw_list;
	ImDrawData draw_data;

	ImU32 GetU32(SDK::FColor _color)
	{
		return ((_color.A & 0xff) << 24) + ((_color.B & 0xff) << 16) + ((_color.G & 0xff) << 8)
			+ (_color.R & 0xff);
	}
	const ImU32 black = ((255 & 0xff) << 24) + ((0 & 0xff) << 16) + ((0 & 0xff) << 8) + (0 & 0xff);
public:
	void initialize();
	void get_fonts();
	void clear_draw_list();
	void begin_scene();
	ImDrawList* render_scene();

	float render_text(const std::string& text, ImVec2 position, float size, SDK::FColor color, bool center = false, bool outline = true, ImFont* pFont = NULL);

	float render_text(ImDrawList* drawlist, const std::string text, ImVec2 pos, float size, ImU32 color, bool center = false, bool outline = true, ImFont* pFont = NULL);

	void render_circle3d(SDK::FVector position, float points, float radius, SDK::FColor color, SDK::APlayerController* controller);

	void render_image(ImTextureID user_texture_id, const ImVec2& a, const ImVec2& b, const ImVec2& uv_a = ImVec2(0, 0), const ImVec2& uv_b = ImVec2(1, 1), ImU32 col = 0xFFFFFFFF) {
		draw_list->AddImage(user_texture_id, a, b, uv_a, uv_b, col);
	}

	template <class T>
	inline void render_boxbytype(T x1, T y1, T x2, T y2, SDK::FColor color, float thickness = 1.f, int type = 0) {
		if (type == 0)
			RenderBox(x1, y1, x2, y2, color, thickness);
		else if (type == 1)
			RenderCoalBox(x1, y1, x2, y2, color);
		else if (type == 2)
			RenderBox(x1, y1, x2, y2, color, thickness, 8.f);
	}

	template <class T>
	inline void render_boxfilledbytype(T x1, T y1, T x2, T y2, SDK::FColor color, float thickness = 1.f, int type = 0) {
		if (type == 0 || type == 1)
			render_boxfilled(x1, y1, x2, y2, color, thickness);
		else if (type == 2)
			render_boxfilled(x1, y1, x2, y2, color, thickness, 8.f);
	}

	template <class T>
	inline void render_coalbox(T x1, T y1, T x2, T y2, SDK::FColor color, float th = 1.f) {
		int w = x2 - x1;
		int h = y2 - y1;

		int iw = w / 4;
		int ih = h / 4;
		// top
		render_line(x1, y1, x1 + iw, y1, color, th);					// left
		render_line(x1 + w - iw, y1, x1 + w, y1, color, th);			// right
		render_line(x1, y1, x1, y1 + ih, color, th);					// top left
		render_line(x1 + w - 1, y1, x1 + w - 1, y1 + ih, color, th);	// top right
																	// bottom
		render_line(x1, y1 + h, x1 + iw, y1 + h, color, th);			// left
		render_line(x1 + w - iw, y1 + h, x1 + w, y1 + h, color, th);	// right
		render_line(x1, y1 + h - ih, x1, y1 + h, color, th);			// bottom left
		render_line(x1 + w - 1, y1 + h - ih, x1 + w - 1, y1 + h, color, th);	// bottom right
	}

	template <class T>
	inline void render_box(T x1, T y1, T x2, T y2, SDK::FColor color, float thickness = 1.f, float rounding = 0.f) {
		draw_list->AddRect(ImVec2(float(x1), float(y1)), ImVec2(float(x2), float(y2)), GetU32(color), rounding, 15, thickness);
	}
	inline void render_box(RECT r, SDK::FColor color, float thickness = 1.f, float rounding = 0.f) {
		render_box(r.left, r.top, r.right, r.bottom, color, thickness, rounding);
	}
	template <class T>
	inline void render_boxfilled(T x1, T y1, T x2, T y2, SDK::FColor color, float thickness = 1.f, float rounding = 0.f) {
		draw_list->AddRectFilled(ImVec2(float(x1), float(y1)), ImVec2(float(x2), float(y2)), GetU32(color), rounding, 15);
	}
	template <class T>
	inline void render_line(T x1, T y1, T x2, T y2, SDK::FColor color, float thickness = 1.f) {
		draw_list->AddLine(ImVec2(float(x1), float(y1)), ImVec2(float(x2), float(y2)), GetU32(color), thickness);
	}
	template <class T>
	inline float render_text(const std::string& text, T x, T y, float size, SDK::FColor clr, bool center = false, bool outline = true, ImFont* pFont = NULL) {
		return render_text(text, ImVec2(float(x), float(y)), size, clr, center, outline, pFont);
	}
	template <class T>
	inline void render_circle(T x, T y, float radius, int points, SDK::FColor color, float thickness = 1.f) {
		draw_list->AddCircle(ImVec2(float(x), float(y)), radius, GetU32(color), points, thickness);
	}
	template <class T>
	inline void render_circlefilled(T x, T y, float radius, int points, SDK::FColor color) {
		draw_list->AddCircleFilled(ImVec2(x, y), radius, GetU32(color), points);
	}
};

extern c_render g_render;