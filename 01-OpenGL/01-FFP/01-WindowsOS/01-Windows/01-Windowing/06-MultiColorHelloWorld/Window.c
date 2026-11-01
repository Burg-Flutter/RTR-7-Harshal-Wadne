//Header Files
#include <stdio.h>
#include<windows.h>
#include "Harshal.h"
//macros
#define WIN_WIDTH 800
#define WIN_HEIGHT 600

//Global function declarations
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM); //not called anywhere in code it is called by system/loader //all are typedef not macros

//Entry Point Function

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpszCmdLine, int iCmdShow) { //typedef all ,EntryPoint fnction
	//printf("prev INstance %d", hPrevInstance);
//int __stdcall WinMain(unsigned int HISNTANCE hInstance,) 
//Variable declarations
	WNDCLASSEX wndclass; //typedef
	HWND hwnd = NULL;
	MSG msg;   //typedef
	TCHAR szAppName[] = TEXT("RTR7_065_HJW");

//Code
//WNDCLASSEX initialization
	wndclass.cbSize = sizeof(WNDCLASSEX);
	wndclass.style = CS_HREDRAW | CS_VREDRAW; //macro
	wndclass.cbClsExtra = 0;
	wndclass.cbClsExtra = 0;
	wndclass.lpfnWndProc = WndProc;
	wndclass.hInstance = hInstance;
	wndclass.hbrBackground = (HBRUSH)GetStockObject(GRAY_BRUSH); //macro black_brush
	wndclass.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(MYICON)); //macro
	wndclass.hCursor = LoadCursor(NULL, IDC_ARROW); //macro
	wndclass.lpszClassName = szAppName;
	wndclass.lpszMenuName = NULL;
	wndclass.hIconSm = LoadIcon(hInstance, MAKEINTRESOURCE(MYICON)); //macro

//Register above WNDCLASS
	RegisterClassEx(&wndclass);

//CENTERING
	int screenWidth = GetSystemMetrics(SM_CXSCREEN);
	int screenHeight = GetSystemMetrics(SM_CYSCREEN);

//create the Window
	hwnd = CreateWindow(szAppName,
		TEXT("RTR-7-Harshal-Wadne\01-OpenGL\01-FFP\01-WindowsOS\01-Windows\01-Windowing\04-Messages : Harshal Wadne"),
		WS_OVERLAPPEDWINDOW, //macro
		screenWidth/2-WIN_WIDTH/2, //macro
		screenHeight/2 - WIN_HEIGHT/2, //macro
		WIN_WIDTH, //macro
		WIN_HEIGHT, //macro
		NULL,
		NULL,
		hInstance,
		NULL);
//show Window
	ShowWindow(hwnd, iCmdShow);

//update the window to paint its background
	UpdateWindow(hwnd);

//message loop

	while (GetMessage(&msg, NULL, 0, 0))
	{
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}
	
	return((int)msg.wParam);

}
//Global variable declaration
int iPaintFlag = -1;

LRESULT CALLBACK WndProc(HWND hwnd, UINT iMsg, WPARAM wParam, LPARAM lParam)  //wnd proc la OS call karte 
	{
	//code
	//Variable declarations
	HDC hdc;
	PAINTSTRUCT ps;
	RECT rc;
	TCHAR str[] = TEXT("Hello World !!!");
		switch (iMsg)
		{
		case WM_DESTROY : 
			PostQuitMessage(100); //alt + f4 manjhe same destroy current focused window 
			break;
		case WM_CREATE :
			break;
		case WM_SETFOCUS :
			break;
		case WM_KILLFOCUS :
			break;
		case WM_SIZE :
			break;
		case WM_KEYDOWN :
			switch (wParam) {
			case VK_ESCAPE :
				break;
			default :
				break;
			}
			break;
		case WM_CHAR : 
			switch (wParam) {
			case 'F' :
			case 'f' :
				break;
			case 'C':
			case 'c':
				iPaintFlag = 4;
				InvalidateRect(hwnd, NULL, TRUE);
				break;
			case 'M':
			case 'm':
				iPaintFlag = 5;
				InvalidateRect(hwnd, NULL, TRUE);
				break;
			case 'R':
			case 'r':
				iPaintFlag = 1;
				InvalidateRect(hwnd, NULL, TRUE);
				break;
			case 'B':
			case 'b':
				iPaintFlag = 3;
				InvalidateRect(hwnd, NULL, TRUE);
				break;
			case 'Y':
			case 'y':
				iPaintFlag = 6;
				InvalidateRect(hwnd, NULL, TRUE);
				break;
			case 'G':
			case 'g':
				iPaintFlag = 2;
				InvalidateRect(hwnd, NULL, TRUE);
				break;
			default:
				iPaintFlag = -1;
				InvalidateRect(hwnd, NULL, TRUE);
				break;
			}
		case WM_PAINT :
			GetClientRect(hwnd, &rc);
			//hdc = GetDC(hwnd); //hdc mean handle to DC (Device context);
			hdc = BeginPaint(hwnd, &ps);
			SetBkColor(hdc, RGB(0,0,0));
			if (iPaintFlag == 1)
				SetTextColor(hdc, RGB(255, 0, 0));
			else if(iPaintFlag == 2)
				SetTextColor(hdc, RGB(0, 255, 0));
			else if(iPaintFlag == 3)
				SetTextColor(hdc, RGB(0, 0, 255));
			else if (iPaintFlag == 4)
				SetTextColor(hdc, RGB(0, 255, 255));
			else if (iPaintFlag == 5)
				SetTextColor(hdc, RGB(255, 0, 255));
			else if (iPaintFlag == 6)
				SetTextColor(hdc, RGB(255, 255, 0));
			else 
					SetTextColor(hdc, RGB(255, 255, 255));
			DrawText(hdc, str, -1, &rc, DT_SINGLELINE | DT_CENTER | DT_VCENTER);
			EndPaint(hwnd, &ps);
			//ReleaseDC(hwnd, hdc);
			break;
		case WM_CLOSE :
		default : 
			break;
		}
		return (DefWindowProc(hwnd, iMsg, wParam, lParam)); //default window procedure DefWindowProc
		                                  //wParam ---> word param , lParam -----> long param these both are also called message parameters 

	}