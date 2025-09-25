#pragma once
#include "../sdk/classes.h"
#include <map>
#include <Windows.h>
#include <vector>

struct draw_object {
	FVector2D pos;
	FVector2D size;
};

enum theme : int{
	Text_col,
	FilledCircle_col,
	FilledRect_col,
	Window_col,
	Button_col,
	Checkbox_col,
	Border_col,
	COUNT
};

namespace input {
	static bool keyStates[256];
	static bool lastKeyStates[256];
	inline FVector2D mousePos;

	void Update();
	bool IsKeyPressed(int virtualKey);
	bool IsKeyDown(int virtualKey);
	bool IsKeyReleased(int virtualKey);
}

namespace gui {
	inline UCanvas* canv;
	inline draw_object last_drawed_object;

	inline UFont* def_font = nullptr;
	inline FLinearColor def_theme[COUNT];
	inline FVector2D window_pos;

	void SetFont(UFont* font);
	bool IsHovered();
	bool IsPressed();
	void SetColor(int color_id, FLinearColor color);

	void Text(const wchar_t* text, FVector2D pos, float size = 0.55f);
	void TextEx(const wchar_t* text, FVector2D pos, FLinearColor color, float size = 0.55f);
	void Line(FVector2D posA, FVector2D posB, FLinearColor color = def_theme[Border_col], float thick = 1.f);
	void Rect(FVector2D pos, FVector2D size, FLinearColor color = def_theme[Border_col], float thick = 1.f);

	void FilledCircle(FVector2D screenPos, float radius, float sides = 32.f);
	void FilledRect(FVector2D screenPos, FVector2D size);
	void FilledRectEx(FVector2D screenPos, FVector2D size, FLinearColor color);

	void Window(const wchar_t* name, FVector2D pos, FVector2D size, bool border = false);
	bool Button(const wchar_t* name, FVector2D pos, FVector2D size = FVector2D(100.f, 30.f), bool border = false);
	void Checkbox(const wchar_t* name, bool* value, FVector2D pos);
	void Combo(const wchar_t* name, std::vector<const wchar_t*>items, int* out_item, FVector2D pos);
	void Tabs(std::vector<const wchar_t*>tabs, int* active, FVector2D pos, FVector2D tab_sz = { 60.f, 30.f });

	void Init(UCanvas* canvas);
	void SetupTheme();
}
