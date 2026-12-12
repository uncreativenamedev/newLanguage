#include "functionInterface.h"

#if TE_RENDERER_2D_SOFTWARE == TE_RENDERER_2D_SOFTWARE_WINAPI

void te_window_interface_setup(struct te_Program* program) {
	uint16_t className[256];
	WNDCLASSEXW wndClass;
	wndClass.cbSize = sizeof(WNDCLASSEXW);
	wndClass.style = CS_OWNDC;
	wndClass.lpfnWndProc = te_window_implementation_winapi_wndProc;
	wndClass.cbClsExtra = 0;
	wndClass.cbWndExtra = 0;
	wndClass.hInstance = program->operatingSystem.programHandle;
#if TE_IDE == TE_IDE_VISUAL_STUDIO
	wndClass.hIcon = LoadIconW(program->operatingSystem.programHandle, MAKEINTRESOURCEW(IDI_ICON1));
#endif
	wndClass.hCursor = LoadCursorW(0, IDC_ARROW);
	wndClass.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
	wndClass.lpszMenuName = NULL;
	className[0] = UINT16_C('t');
	className[1] = UINT16_C('e');
	className[2] = UINT16_C('_');
	className[3] = UINT16_C('i');
	className[4] = UINT16_C('d');
	className[5] = UINT16_C('e');
	className[6] = UINT16_C('c');
	className[7] = UINT16_C(0);
	wndClass.lpszClassName = (LPCWSTR)className;
	wndClass.hIconSm = NULL;
	if (RegisterClassExW(&wndClass) == 0)
		program->errorValue = TE_ERROR_WINDOW_WINDOWS_REGISTER_CLASS_FAILED;
	else {
		uint16_t windowName[256];
		windowName[0] = UINT16_C('t');
		windowName[1] = UINT16_C('e');
		windowName[2] = UINT16_C('_');
		windowName[3] = UINT16_C('i');
		windowName[4] = UINT16_C('d');
		windowName[5] = UINT16_C('e');
		windowName[6] = UINT16_C('w');
		windowName[7] = UINT16_C(0);
		program->window.windowHandle = CreateWindowExW(WS_EX_APPWINDOW, (LPCWSTR)className, (LPCWSTR)windowName, WS_POPUP | WS_VISIBLE, 0, 0, 3200, 1080, (HWND)NULL, (HMENU)NULL, program->operatingSystem.programHandle, (LPVOID)program);
		if (program->window.windowHandle == 0)
			program->errorValue = TE_ERROR_WIND0W_WINDOWS_CREATE_WINDOW_FAILED;
	}
}

void te_window_interface_run(struct te_Program* program) {
	ShowWindow(program->window.windowHandle, SW_SHOWNORMAL);
	while (GetMessage(&program->window.message, NULL, 0, 0) > 0) {
		TranslateMessage(&program->window.message);
		DispatchMessageW(&program->window.message);
	}
}
#endif