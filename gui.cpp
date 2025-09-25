#include "gui.h"

namespace gui {
	void SetupTheme() {
		def_theme[Text_col]			= FLinearColor(1.f, 1.f, 1.f, 1.f);
		def_theme[FilledCircle_col] = FLinearColor(1.f, 1.f, 1.f, 1.f);
		def_theme[FilledRect_col]	= FLinearColor(1.f, 1.f, 1.f, 1.f);
		def_theme[Window_col]		= FLinearColor(0.0200, 0.0196, 0.0196, 1.f);
		def_theme[Button_col]		= FLinearColor(0.0370f, 0.187f, 0.370f, 1.f);
		def_theme[Checkbox_col]		= FLinearColor(0.0370f, 0.187f, 0.370f, 1.f);
		def_theme[Border_col]		= FLinearColor(1.f, 1.f, 1.f, 1.f);
	}

	void Init(UCanvas* canvas) {
		canv = canvas;		
		if (!def_font) { def_font = UFont::GetFont(); } //use "Roboto.Roboto"
	}

	void SetFont(UFont* font) {
		def_font = font;
	}

	bool IsHovered() {
		if ((input::mousePos.X > last_drawed_object.pos.X && input::mousePos.Y > last_drawed_object.pos.Y) and (input::mousePos.X < last_drawed_object.pos.X + last_drawed_object.size.X && input::mousePos.Y < last_drawed_object.pos.Y + last_drawed_object.size.Y)) {
			return true;
		}
		return false;
	}
	
	bool IsPressed() {
		if (IsHovered() and (input::IsKeyPressed(VK_LBUTTON) or input::IsKeyPressed(VK_RBUTTON))) {
			return true;
		}
		return false;
	}

	void SetColor(int color_id, FLinearColor color) {
		def_theme[color_id] = color;
	}

	void Text(const wchar_t* text, FVector2D pos, float size) {
		canv->K2_DrawText(def_font, FString(text), pos, { size, size }, def_theme[Text_col], false, { 0.0f, 0.0f, 0.0f, 0.0f }, { pos.X + 1.f, pos.Y + 1.f }, false, true, true, { 0.0f, 0.0f, 0.0f, 0.30f });
		last_drawed_object = { pos, {size, size} };
	}

	void TextEx(const wchar_t* text, FVector2D pos, FLinearColor color, float size) {
		canv->K2_DrawText(def_font, FString(text), pos, { size, size }, color, false, { 0.0f, 0.0f, 0.0f, 0.0f }, { pos.X + 1.f, pos.Y + 1.f }, false, true, true, { 0.0f, 0.0f, 0.0f, 0.30f });
		last_drawed_object = { pos, {size, size} };

	}

	void Line(FVector2D posA, FVector2D posB, FLinearColor color, float thick) {
		canv->K2_DrawLine(posA, posB, thick, color);
	}

	void Rect(FVector2D pos, FVector2D size, FLinearColor color, float thick) {
		canv->K2_DrawBox(pos, size, thick, color);
		last_drawed_object = { pos, size };
	}

	void FilledCircle(FVector2D screenPos, float radius, float sides) {
		canv->K2_DrawPolygon(nullptr, screenPos, { radius, radius }, sides, def_theme[FilledCircle_col]);
		last_drawed_object = { screenPos, { radius, radius } };
	}

	void FilledRect(FVector2D screenPos, FVector2D size) {
		FilledRectEx(screenPos, size, def_theme[FilledRect_col]);
	}

	void FilledRectEx(FVector2D screenPos, FVector2D size, FLinearColor color) {
		canv->K2_DrawTexture(canv->DefaultTexture, screenPos, size, {0, 0}, {1, 1}, color, EBlendMode::BLEND_Translucent, 0.0f, {0, 0});
		last_drawed_object = { screenPos, size };
	}

	void Window(const wchar_t* name, FVector2D pos, FVector2D size, bool border) {
		if (window_pos.IsZero()) window_pos = pos;

		FilledRectEx(window_pos, size, def_theme[Window_col]);
		if(border) Rect(window_pos, size, def_theme[Border_col]);

		SetColor(FilledRect_col, FLinearColor(0.f, 0.f, 0.f, 0.5f));
		FilledRect(window_pos, FVector2D(size.X, 20.f));
		if (IsHovered() and input::IsKeyDown(VK_LBUTTON)) {
			window_pos = input::mousePos - FVector2D(size.X / 2, 10.f); //shit
		}

		canv->K2_DrawText(def_font, FString(name), { window_pos.X + size.X / 2, window_pos.Y + 10.f }, { 0.45f, 0.45f }, def_theme[Text_col], false, { 0.0f, 0.0f, 0.0f, 0.0f }, { pos.X + 1.f, pos.Y + 1.f }, true, true, false, { 0.0f, 0.0f, 0.0f, 0.30f });

		//last_drawed_object = { window_pos, size };
	}

	bool Button(const wchar_t* name, FVector2D pos, FVector2D size, bool border) {
		FilledRectEx(window_pos + pos, size, def_theme[Button_col]);
		canv->K2_DrawText(def_font, FString(name), { window_pos.X + pos.X + size.X / 2, window_pos.Y + pos.Y + size.Y / 2 }, { 0.55f, 0.55f }, def_theme[Text_col], false, { 0.0f, 0.0f, 0.0f, 0.0f }, { pos.X + 1.f, pos.Y + 1.f }, true, true, false, { 0.0f, 0.0f, 0.0f, 0.30f });
		if(border) Rect(window_pos + pos, size, def_theme[Border_col]);
		return IsPressed();
	}

	void Checkbox(const wchar_t* name, bool* value, FVector2D pos) {
		Text(name, { window_pos.X + (pos.X + 30.f) , window_pos.Y + (pos.Y + 10.f) });
		Rect(window_pos + pos, {20.f,20.f}, def_theme[Border_col]);
		if (IsPressed()) { *value = !*value; }
		if (*value) {
			FilledRectEx(window_pos + (pos + 2.5f), { 14.1f, 14.1f }, def_theme[Checkbox_col]);
		}
	}

	void Combo(const wchar_t* name, std::vector<const wchar_t*>items, int* out_item, FVector2D pos) {
		Text(name, { window_pos.X + pos.X , window_pos.Y + pos.Y });
		static bool opened = false;
		if (Button(items[*out_item], { pos.X , pos.Y + 10.f }, { 100.f, 20.f })) opened = !opened;
		if (opened) {
			Rect(window_pos + FVector2D(pos.X, pos.Y + 35.f), {101.f, (items.size() * 15.f) + 1.f });
			for (int i = 0; i < items.size(); i++) {
				auto item = items[i];
				if (Button(item, { pos.X, (pos.Y + 35.f + (i * 15.f)) }, { 100.f, 15.f })) {
					*out_item = i;
					opened = false;
				}
			}
		}
	}

	void Tabs(std::vector<const wchar_t*>tabs, int* active, FVector2D pos, FVector2D tab_sz) {
		for (int i = 0; i < tabs.size(); i++) {
			if (Button(tabs[i], { pos.X + (i * tab_sz.X), pos.Y }, tab_sz)) {
				*active = i;
			}
			Rect(window_pos + FVector2D(pos.X + (*active * tab_sz.X), pos.Y), tab_sz);
		}
	}

}

namespace input {
	void Update() {
		POINT mPos;
		GetCursorPos(&mPos);
		ScreenToClient(GetForegroundWindow(), &mPos);

		mousePos = { (float)mPos.x, (float)mPos.y };

		memcpy(lastKeyStates, keyStates, sizeof(keyStates));
		for (int key = 0; key < 256; key++) {
			keyStates[key] = (GetAsyncKeyState(key) & 0x8000) != 0;
		}
	}

	bool IsKeyPressed(int virtualKey) {
		return keyStates[virtualKey] && !lastKeyStates[virtualKey];
	}

	bool IsKeyDown(int virtualKey) {
		return keyStates[virtualKey];
	}

	bool IsKeyReleased(int virtualKey) {
		return !keyStates[virtualKey] && lastKeyStates[virtualKey];
	}
}
