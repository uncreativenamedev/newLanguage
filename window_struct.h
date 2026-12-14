#pragma once
#include "defineUniversal.h"
#if TE_RENDERER_2D_SOFTWARE == TE_RENDERER_2D_SOFTWARE_WINAPI

struct te_Window {
	HWND windowHandle;
	MSG message;
	HDC frontBufferDeviceContextHandle;
	HDC backBufferDeviceContextHandle;
	HBITMAP currentBitmapHandle;
	HBITMAP previousBitmapHandle;
	uint32_t* bitmap; //pointer to windows bitmap that covers a window that takes up 1 2/3 1920*1080 displays. ie 3200 * 1080 = 3456000
};
#elif TE_RENDERER_2D_SOFTWARE == TE_RENDERER_2D_SOFTWARE_WAYLAND

struct te_Window {

};
#endif