#if 0
#include "GDIDisplay.h"
#include <windows.h>
#include <stdio.h>
#include <assert.h>
void GDI_DrawAll()
{
}
PAINTSTRUCT GDI_PaintDat;
HDC GDI_Ctx;
LPRECT GDI_TestRect;
LRESULT CALLBACK GDI_Windowcallback(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	switch (msg)
	{
		
	case WM_CREATE:
		break;
	case WM_CLOSE:
		PostQuitMessage(0);
		break;
	case WM_PAINT:
		InvalidateRect(hwnd, GDI_TestRect, FALSE);
		GDI_Ctx = BeginPaint(hwnd,&GDI_PaintDat);
		//TextOut(GDI_Ctx,0,0,L"Test!",6);
		//assert(GDI_Ctx != NULL);
		//SelectObject(GDI_Ctx, GetStockObject(BLACK_BRUSH));
	    FillRect(GDI_PaintDat.hdc, &GDI_TestRect, GetStockObject(BLACK_BRUSH));
		//Rectangle(GDI_PaintDat.hdc,64,64,64,64);
		EndPaint(hwnd,&GDI_PaintDat);
		
		break;
	default:
		return DefWindowProc(hwnd,msg,wParam,lParam);
	}
}

void GDI_CreateWin(int w, int h)
{
	WNDCLASSEX wnd_class;
	wnd_class.cbSize = sizeof(wnd_class);
	wnd_class.style = CS_HREDRAW | CS_VREDRAW;
	wnd_class.lpfnWndProc = GDI_Windowcallback;
	wnd_class.hInstance = GetModuleHandle(NULL);
	wnd_class.cbClsExtra = 0;
	wnd_class.cbWndExtra = 0;
	wnd_class.hIcon = NULL;
	wnd_class.hCursor = NULL;
	//TransparentBlt
	wnd_class.hbrBackground = GetStockObject(DKGRAY_BRUSH);
	wnd_class.lpszMenuName = NULL;
	wnd_class.lpszClassName = L"GDIWINDOW";
	wnd_class.hIconSm = NULL;
	if (RegisterClassExW(&wnd_class) == 0) {
		MessageBox(NULL, strerror(GetLastError()),L"FATAL ERROR" ,MB_ICONERROR);
	}
	hwnd = CreateWindowExW(NULL,L"GDIWINDOW", L"Test", WS_OVERLAPPEDWINDOW | WS_VISIBLE, CW_USEDEFAULT, CW_USEDEFAULT, w, h, NULL, NULL, GetModuleHandle(NULL), NULL);
	if(hwnd == NULL){
		printf("Failed to create GDIWINDOW! %i\n",GetLastError());
		exit(-1);
		//MessageBox(NULL, strerror(GetLastError()),"FATAL ERROR" ,MB_ICONERROR);
	}
	GDI_TestRect = malloc(sizeof(RECT));
	if (GDI_TestRect == NULL) {
		printf("Failed to allocate GDI_TestRect %s\n", strerror(errno));
		exit(-2);
	}
	GDI_TestRect->left = 64;
	GDI_TestRect->right = 0;
	GDI_TestRect->top = 64;
	GDI_TestRect->bottom = 0;
	//InvalidateRect(hwnd, GDI_TestRect,FALSE);
	ShowWindow(hwnd, 1);
	
}


void GDI_StartEventLoop()
{
	MSG msg;
	while (GetMessage(&msg, NULL, 0, 0)) {
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}
	UpdateWindow(hwnd);
}
void GDI_ShowWin() {
	ShowWindow(hwnd, 1);
	
}
#endif