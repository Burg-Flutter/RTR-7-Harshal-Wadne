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
		TEXT("C:\MyProject\RTR-7-Harshal-Wadne\01-OpenGL\01-FFP\01-WindowsOS\01-Windows\01-Windowing\03-MessageBoxWithStrings : Harshal Wadne"),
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
	TCHAR str[255];
	wsprintf(str, TEXT("%d"), (int)msg.wParam);
	MessageBox(NULL, str, TEXT("WPARAM"), MB_OK);
	return((int)msg.wParam);

}

LRESULT CALLBACK WndProc(HWND hwnd, UINT iMsg, WPARAM wParam, LPARAM lParam)  //wnd proc la OS call karte 
	{
	//code
		switch (iMsg)
		{
		case WM_DESTROY : 
			MessageBox(hwnd, TEXT("WM_DESTROY is recieved"), TEXT("Message"), MB_OK);
			PostQuitMessage(100); //alt + f4 manjhe same destroy current focused window 
			break;
		case WM_CREATE :
			MessageBox(hwnd, TEXT("WM_CREATE is recieved"), TEXT("Message"), MB_OK);
			break;
		case WM_SETFOCUS :
			//MessageBox(hwnd, TEXT("WM_SETFOCUS is recieved"), TEXT("Message"), MB_OK);
			break;
		case WM_KILLFOCUS :
			break;
		case WM_SIZE :
			MessageBox(hwnd, TEXT("WM_SIZE is recieved"), TEXT("Message"), MB_OK);
			break;
		case WM_KEYDOWN :
			switch (wParam) {
			case VK_ESCAPE :
				MessageBox(hwnd, TEXT("WM_KEYDOWN:ESCAPE key is pressed is recieved"), TEXT("Message"), MB_OK);
				break;
			default :
				break;
			}
			break;
		case WM_CHAR : 
			switch (wParam) {
			case 'F' :
			case 'f' :
				MessageBox(hwnd, TEXT("WM_CHAR:F key is pressed is recieved"), TEXT("Message"), MB_OK);
				break;
			case 'A':
			case 'a':
			{
				TCHAR str[255];
				int a = 25;
				int b = 38;
				int sum = a + b;

				wsprintf(str, TEXT("The sum of %d AND %d is %d"), a, b, sum);
				MessageBox(hwnd, str, TEXT("Addition Result"), MB_OK);
			}
			break;
			default:
				break;
			}
		case WM_CLOSE :
			MessageBox(hwnd, TEXT("WM_CLOSE is recieved"), TEXT("Message"), MB_OK);
		default : 
			break;
		}
		return (DefWindowProc(hwnd, iMsg, wParam, lParam)); //default window procedure DefWindowProc
		                                  //wParam ---> word param , lParam -----> long param these both are also called message parameters 

	}