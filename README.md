Menu example:
```
void PostRender(UGameViewportClient* vp, UCanvas* Canvas) {	
	input::Update();
	gui::SetupTheme();
	gui::Init(Canvas);

	if (input::IsKeyPressed(VK_DELETE)) { open = !open; }

	if (open) {
		gui::Window(L"[UE4-Gui-By-tttvxs]", { 110.f, 110.f }, { 300.f, 400.f });
    	gui::Tabs({ L"Test1", L"Test2", L"Test3", L"Test4" }, &tabs, { 10.f, 30.f }, { 70.f, 20.f });
    	gui::Checkbox(L"Test", &test, { 20.f, 70.f });
		if(gui::Button(L"Close", {10.f, 360.f})) { open = !open; }
	}
}
```
Preview:

<img width="302" height="400" alt="image" src="https://github.com/user-attachments/assets/90bc222f-b844-4738-b577-9cc55bfd7891" />
