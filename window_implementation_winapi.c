#include "window_implementation_winapi.h"

#if TE_RENDERER_2D_SOFTWARE == TE_RENDERER_2D_SOFTWARE_WINAPI

HBITMAP te_window_implementation_winapi_bitmapHandleSetup(struct te_Program* program) {
	BITMAPINFO bitmapInfo = { 0 };
	bitmapInfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	bitmapInfo.bmiHeader.biWidth = 3200;
	bitmapInfo.bmiHeader.biHeight = (-1) * (1080); //this makes the origin the top left corner
	bitmapInfo.bmiHeader.biPlanes = 1;
	bitmapInfo.bmiHeader.biBitCount = 32;
	bitmapInfo.bmiHeader.biCompression = BI_RGB;
	return CreateDIBSection(program->window.frontBufferDeviceContextHandle, &bitmapInfo, DIB_RGB_COLORS, (void**)&program->window.bitmap, NULL, 0);
}

LRESULT CALLBACK te_window_implementation_winapi_wndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
	LRESULT returnValue = 0;
	struct te_Program* program = NULL;
	if (msg == WM_NCCREATE) {
		CREATESTRUCT* pCreate = (CREATESTRUCT*)lParam;
		program = (struct te_Program*)pCreate->lpCreateParams;
		SetWindowLongPtr(hwnd, GWLP_USERDATA, (LONG_PTR)program);
	}
	else
		program = (struct te_Program*)GetWindowLongPtr(hwnd, GWLP_USERDATA);
	if (program != NULL) {
		switch (msg) {
		case WM_KEYDOWN:
			switch (wParam) {
			case VK_ESCAPE:
				DestroyWindow(program->window.windowHandle);
				break;
			case 'X':
#if TE_TEST_STATUS == TE_TEST_ENABLED
				for (size_t currentElement = 0; currentElement < 3456000; ++currentElement) {
					program->window.bitmap[currentElement] = 0b11111111'11111111'11111111'11111111;
				}
				InvalidateRect(program->window.windowHandle, NULL, FALSE);
#endif
				break;
			case 'C':
#if TE_TEST_STATUS == TE_TEST_ENABLED
				for (size_t currentElement = 0; currentElement < 3456000; currentElement += 4) {
					program->window.bitmap[currentElement] = 0b11111111'00000000'10011111'11111111;
				}
				InvalidateRect(program->window.windowHandle, NULL, FALSE);
#endif
				break;
			}
			break;
		case WM_CREATE:
			program->window.frontBufferDeviceContextHandle = GetDC(program->window.windowHandle);
			program->window.backBufferDeviceContextHandle = CreateCompatibleDC(program->window.frontBufferDeviceContextHandle);
			program->window.currentBitmapHandle = te_window_implementation_winapi_bitmapHandleSetup(program);
			if (program->window.currentBitmapHandle == NULL)
				program->errorValue = TE_ERROR_WINDOW_WINDOWS_CREATE_CURRENT_BITMAP_HANDLE;
			else
				program->window.previousBitmapHandle = (HBITMAP)SelectObject(program->window.backBufferDeviceContextHandle, program->window.currentBitmapHandle);
			break;
		case WM_DESTROY:
			ReleaseDC(program->window.windowHandle, program->window.frontBufferDeviceContextHandle);
			DeleteDC(program->window.backBufferDeviceContextHandle);
			if (program->window.currentBitmapHandle != NULL)
				DeleteObject(program->window.currentBitmapHandle);
			PostQuitMessage(0);
			break;
		case WM_PAINT:
			PAINTSTRUCT paintStruct;
			BeginPaint(program->window.windowHandle, &paintStruct);
			program->window.previousBitmapHandle = (HBITMAP)SelectObject(program->window.backBufferDeviceContextHandle, program->window.currentBitmapHandle);
			BitBlt(program->window.frontBufferDeviceContextHandle, 0, 0, 3200, 1080, program->window.backBufferDeviceContextHandle, 0, 0, SRCCOPY);
			SelectObject(program->window.backBufferDeviceContextHandle, program->window.previousBitmapHandle);
			EndPaint(program->window.windowHandle, &paintStruct);
			break;
		default:
			returnValue = DefWindowProcW(hwnd, msg, wParam, lParam);
			break;
		}
	}
	return returnValue;
}
#endif