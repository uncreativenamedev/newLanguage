#pragma once
#include "program_struct.h"
#if TE_RENDERER_2D_SOFTWARE == TE_RENDERER_2D_SOFTWARE_WINAPI

HBITMAP te_window_implementation_winapi_bitmapHandleSetup(struct te_Program* program);

LRESULT CALLBACK te_window_implementation_winapi_wndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
#endif