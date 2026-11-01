//Header Files
#include <stdio.h> //for file I/O
#include <windows.h>
#include <stdlib.h>
#include <math.h>

//open gl related header files 
#include <gl/GL.h>
#include <gl/glu.h>
#include "OGL.h"

//link with opengl import library
#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "GLU32.lib")

//macros
#define WIN_WIDTH 800
#define WIN_HEIGHT 600

//Global function declarations
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM); //not called anywhere in code it is called by system/loader //all are typedef not macros

//global variable declarations
HWND ghwnd = NULL;
HDC ghdc = NULL;
HGLRC ghrc = NULL;
BOOL bFullScreen = FALSE;
DWORD dwStyle;
WINDOWPLACEMENT wpPrev;
FILE* gpFile = NULL;
BOOL beActiveWindow = FALSE;
BOOL escapeKeyIsPressed = FALSE;

//Entry Point Function

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpszCmdLine, int iCmdShow) { //typedef all ,EntryPoint fnction
	//printf("prev INstance %d", hPrevInstance);
//int __stdcall WinMain(unsigned int HISNTANCE hInstance,) 
// 	   Function declarations
	int initialise(void); //render karay sati initialise karaychi garaj ahe
	void resize(int, int);
	void uninitialise(void);
	void render(void); // render manjhe itha render honare hya function madhi
	void update(void); //
	//Variable declarations
	WNDCLASSEX wndclass; //typedef
	HWND hwnd = NULL;
	MSG msg;   //typedef
	TCHAR szAppName[] = TEXT("RTR7_065_HJW");
	BOOL bDone = FALSE;

	//Code
	// Create log file
	gpFile = fopen("log.txt", "w");
	if (gpFile == NULL) {
		MessageBox(NULL, TEXT("Log file creation failed"), TEXT("Error"), MB_OK);
		exit(0);
	}
	else {
		fprintf(gpFile, "Program started succeessfully \n");
	}
	//WNDCLASSEX initialization
	wndclass.cbSize = sizeof(WNDCLASSEX);
	wndclass.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC; //macro
	wndclass.cbClsExtra = 0;
	wndclass.cbClsExtra = 0;
	wndclass.lpfnWndProc = WndProc;
	wndclass.hInstance = hInstance;
	wndclass.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH); //macro black_brush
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
	hwnd = CreateWindowEx(
		WS_EX_APPWINDOW,
		szAppName,
		TEXT("RTR-7-Harshal-Wadne\1-OpenGL\1-FFP\OpenGL\3-BWtriangle\2-Perspective : Harshal Wadne"),
		WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN | WS_CLIPSIBLINGS, //macro
		screenWidth / 2 - WIN_WIDTH / 2, //macro
		screenHeight / 2 - WIN_HEIGHT / 2, //macro
		WIN_WIDTH, //macro
		WIN_HEIGHT, //macro
		NULL,
		NULL,
		hInstance,
		NULL);
	//set global window handle
	ghwnd = hwnd;
	int iResult = initialise();
	if (iResult != 0) {
		fprintf(gpFile, "HJW : initialise() failed with error code in WinMain \n");
		DestroyWindow(hwnd);
		hwnd = NULL;
	}
	else
		fprintf(gpFile, "HJW : initialise() succeeded in WinMain \n");

	//show Window
	ShowWindow(hwnd, iCmdShow);

	//update the window to paint its background
	UpdateWindow(hwnd);

	SetForegroundWindow(hwnd);
	SetFocus(hwnd);


	//Game loop
	while (bDone == FALSE) {
		if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
			if (msg.message == WM_QUIT)
				bDone = TRUE;
			else {
				TranslateMessage(&msg);
				DispatchMessage(&msg);
			}
		}
		else {
			if (beActiveWindow == TRUE)
			{
				// if escape pressed request exit
				if (escapeKeyIsPressed == TRUE) {
					bDone = TRUE;
				}
				// always update and render while active
				update();
				render();
			}
		}
	}

	//uninitialise
	uninitialise();

	return((int)msg.wParam);

}

LRESULT CALLBACK WndProc(HWND hwnd, UINT iMsg, WPARAM wParam, LPARAM lParam)  //wnd proc la OS call karte 
{
	//local function declarations
	void resize(int, int);
	void uninitialise(void);
	void toggleFullScreen(void);
	//code
	switch (iMsg)
	{
	case WM_DESTROY:
		PostQuitMessage(100); //alt + f4 manjhe same destroy current focused window 
		break;
	case WM_CREATE:
		memset(&wpPrev, 0, sizeof(WINDOWPLACEMENT));
		wpPrev.length = sizeof(WINDOWPLACEMENT);
		break;
	case WM_SETFOCUS:
		beActiveWindow = TRUE;
		break;
	case WM_KILLFOCUS:
		beActiveWindow = FALSE;
		break;
	case WM_SIZE:
		resize(LOWORD(lParam), HIWORD(lParam)); //LOWORD macro , HIWORD macro
		break;
	case WM_KEYDOWN:
		switch (wParam) {
		case VK_ESCAPE:
			escapeKeyIsPressed = TRUE;
			break;
		default:
			break;
		}
		break;
	case WM_CHAR:
		switch (wParam) {
		case 'F':
		case 'f':
			if (bFullScreen == FALSE) {
				toggleFullScreen();
				bFullScreen = TRUE;
			}
			else
			{
				toggleFullScreen();
				bFullScreen = FALSE;
			}
			break;

		default:
			break;
		}
		break;
	case WM_RBUTTONDOWN:
		MessageBox(hwnd, TEXT("Right mouse button is clicked"), TEXT("Message"), MB_OK);
		break;
	case WM_CLOSE:
		uninitialise();
		break;
	default:
		break;
	}
	return (DefWindowProc(hwnd, iMsg, wParam, lParam)); //default window procedure DefWindowProc
	//wParam ---> word param , lParam -----> long param these both are also called message parameters 

}

void toggleFullScreen(void) {
	//variable declarations 
	MONITORINFO mi;
	//code
	if (bFullScreen == FALSE) {
		dwStyle = GetWindowLong(ghwnd, GWL_STYLE);
		if (dwStyle & WS_OVERLAPPEDWINDOW) {
			memset(&mi, 0, sizeof(MONITORINFO));
			mi.cbSize = sizeof(MONITORINFO);
			if (GetWindowPlacement(ghwnd, &wpPrev) && GetMonitorInfo(MonitorFromWindow(ghwnd, MONITORINFOF_PRIMARY), &mi)) {
				SetWindowLong(ghwnd, GWL_STYLE, dwStyle & ~WS_OVERLAPPEDWINDOW);
				SetWindowPos(ghwnd, HWND_TOP, mi.rcMonitor.left, mi.rcMonitor.top, mi.rcMonitor.right - mi.rcMonitor.left, mi.rcMonitor.bottom - mi.rcMonitor.top, SWP_NOZORDER | SWP_FRAMECHANGED);
			}
		}
		ShowCursor(FALSE);
	}
	else {
		SetWindowLong(ghwnd, GWL_STYLE, dwStyle | WS_OVERLAPPEDWINDOW);
		SetWindowPlacement(ghwnd, &wpPrev);
		SetWindowPos(ghwnd, HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOOWNERZORDER | SWP_NOZORDER | SWP_FRAMECHANGED);
		ShowCursor(TRUE);
	}
}

void resize(int width, int height) {
	//code
	if (height <= 0)
		height = 1;

	glViewport(0, 0, (GLsizei)width, (GLsizei)height);
	// perspective projection
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(45.0f, (GLfloat)width / (GLfloat)height, 0.1f, 100.0f); //45.0f ha angle ahe first parameter,

}

int initialise(void) {
	//function declarations
	void resize(int, int);
	void printGLInfo(void);
	//varibale declarations
	PIXELFORMATDESCRIPTOR pfd;
	int iPixelFormatIndex;
	//code
	memset(&pfd, 0, sizeof(PIXELFORMATDESCRIPTOR));
	pfd.nSize = sizeof(PIXELFORMATDESCRIPTOR);
	pfd.nVersion = 1;
	pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER; //macro
	pfd.iPixelType = PFD_TYPE_RGBA; //macro
	pfd.cRedBits = 0;
	pfd.cGreenBits = 0;
	pfd.cBlueBits = 0;
	pfd.cAlphaBits = 0;
	pfd.cDepthBits = 32;
	ghdc = GetDC(ghwnd);
	if (ghdc == NULL) {
		fprintf(gpFile, "GetDC() failed \n");
		return -1;
	}
	else
		fprintf(gpFile, "GetDC() succeeded \n");
	iPixelFormatIndex = ChoosePixelFormat(ghdc, &pfd);
	if (iPixelFormatIndex == 0) {
		fprintf(gpFile, "ChoosePixelFormat() failed \n");
		return -2;
	}
	else
		fprintf(gpFile, "ChoosePixelFormat() succeeded \n");
	if (SetPixelFormat(ghdc, iPixelFormatIndex, &pfd) == FALSE) {
		fprintf(gpFile, "SetPixelFormat() failed \n");
		return -3;
	}
	else
		fprintf(gpFile, "SetPixelFormat() succeeded \n");

	ghrc = wglCreateContext(ghdc);
	if (ghrc == NULL) {
		fprintf(gpFile, "wglCreateContext() failed \n");
		return -4;
	}
	else
		fprintf(gpFile, "wglCreateContext() succeeded \n");

	if (wglMakeCurrent(ghdc, ghrc) == FALSE) {
		fprintf(gpFile, "wglMakeCurrent() failed \n");
		return -5;
	}
	else
		fprintf(gpFile, "wglMakeCurrent() succeeded \n");

	printGLInfo();

	//Note : Rasterizer usually @D monitor madhi #D goshti dakhvaycha kaam karto 

	//enable depth
	glShadeModel(GL_SMOOTH);
	glClearDepth(1.0f); //majha depth buffer madhlya saglya bit cha value majha 1 kr
	//glEnable(GL_DEPTH_TEST); //sagle depth 1 rahune karan depth vegrya asu shaktat so tya sati ha call 
	glDepthFunc(GL_LEQUAL); //lessthan equal manjhe majha depth buffer madhi sagle 1 bhr ani nantr test kr less than equal to 1 kr 
	glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);

	//clear screen color to black for triangle
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

	//warmup resize call
	resize(WIN_WIDTH, WIN_HEIGHT);


	return 0;
}

void printGLInfo(void) {
	//code
	fprintf(gpFile, "OpenGL Vendor : %s\n ", glGetString(GL_VENDOR));
	fprintf(gpFile, "OpenGL Renderer : %s\n ", glGetString(GL_RENDERER));
	fprintf(gpFile, "OpenGL Version : %s\n ", glGetString(GL_VERSION));

}

void update(void) {
	//code
}

void render(void) {
	//function declarations
	void drawJet(void);
	//code
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	//Trinagle

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	
	//draw the fighter jet
	drawJet();

	//do double buffering
	SwapBuffers(ghdc);
}

//Fighter jet (top view) pointing towards right side
//All vertices are in 0..1 space: x = (pixel_x - 650) / 890, y = (pixel_y - 100) / 890
//(nose at y = 0, tail at y = 1, left wingtip at x = 0). The matrix below sizes and turns the jet
void drawJet(void) {
	//variable declarations
	int i;
	const float PI = 3.14159265f;
	//code
	glPushMatrix();
	glTranslatef(0.0f, 0.0f, -12.0f);      //move the jet in front of the camera
	glScalef(2.0f, 2.0f, 1.0f);            //jet size (0..1 space -> OpenGL units)
	glRotatef(90.0f, 0.0f, 0.0f, 1.0f);    //turn nose from top to right side
	glTranslatef(-0.3933f, -0.5f, 0.0f);   //centre of the jet in 0..1 space
	glLineWidth(2.0f);

	//main delta wings (GL_QUADS)
	glColor3f(0.52f, 0.54f, 0.56f);
	glBegin(GL_QUADS);
	glVertex2f(0.3056f, 0.4045f);
	glVertex2f(0.0000f, 0.7865f);
	glVertex2f(0.0000f, 0.8427f);
	glVertex2f(0.3056f, 0.8742f);
	glVertex2f(0.4809f, 0.4045f);
	glVertex2f(0.7865f, 0.7865f);
	glVertex2f(0.7865f, 0.8427f);
	glVertex2f(0.4809f, 0.8742f);
	glEnd();

	//lower wing band (darker strip)
	glColor3f(0.45f, 0.47f, 0.50f);
	glBegin(GL_QUADS);
	glVertex2f(0.0000f, 0.8180f);
	glVertex2f(0.3056f, 0.8180f);
	glVertex2f(0.3056f, 0.8742f);
	glVertex2f(0.0000f, 0.8427f);
	glVertex2f(0.4809f, 0.8180f);
	glVertex2f(0.7865f, 0.8180f);
	glVertex2f(0.7865f, 0.8427f);
	glVertex2f(0.4809f, 0.8742f);
	glEnd();

	//wing outlines (GL_LINE_LOOP and GL_LINES)
	glColor3f(0.20f, 0.20f, 0.22f);
	glBegin(GL_LINE_LOOP);
	glVertex2f(0.3056f, 0.4045f);
	glVertex2f(0.0000f, 0.7865f);
	glVertex2f(0.0000f, 0.8427f);
	glVertex2f(0.3056f, 0.8742f);
	glEnd();
	glBegin(GL_LINE_LOOP);
	glVertex2f(0.4809f, 0.4045f);
	glVertex2f(0.7865f, 0.7865f);
	glVertex2f(0.7865f, 0.8427f);
	glVertex2f(0.4809f, 0.8742f);
	glEnd();
	glBegin(GL_LINES);
	glVertex2f(0.0000f, 0.8180f);
	glVertex2f(0.3056f, 0.8180f);
	glVertex2f(0.4809f, 0.8180f);
	glVertex2f(0.7865f, 0.8180f);
	glEnd();

	//forward canards (GL_TRIANGLE_FAN)
	glColor3f(0.62f, 0.64f, 0.66f);
	glBegin(GL_TRIANGLE_FAN);
	glVertex2f(0.3371f, 0.2528f);
	glVertex2f(0.2449f, 0.3427f);
	glVertex2f(0.2427f, 0.3674f);
	glVertex2f(0.3202f, 0.3483f);
	glVertex2f(0.3618f, 0.3090f);
	glEnd();
	glBegin(GL_TRIANGLE_FAN);
	glVertex2f(0.4494f, 0.2528f);
	glVertex2f(0.5416f, 0.3427f);
	glVertex2f(0.5438f, 0.3674f);
	glVertex2f(0.4663f, 0.3483f);
	glVertex2f(0.4247f, 0.3090f);
	glEnd();
	glColor3f(0.20f, 0.20f, 0.22f);
	glBegin(GL_LINE_LOOP);
	glVertex2f(0.3371f, 0.2528f);
	glVertex2f(0.2449f, 0.3427f);
	glVertex2f(0.2427f, 0.3674f);
	glVertex2f(0.3202f, 0.3483f);
	glVertex2f(0.3618f, 0.3090f);
	glEnd();
	glBegin(GL_LINE_LOOP);
	glVertex2f(0.4494f, 0.2528f);
	glVertex2f(0.5416f, 0.3427f);
	glVertex2f(0.5438f, 0.3674f);
	glVertex2f(0.4663f, 0.3483f);
	glVertex2f(0.4247f, 0.3090f);
	glEnd();

	//fuselage body with nose cone (GL_TRIANGLES + GL_TRIANGLE_FAN)
	glColor3f(0.45f, 0.45f, 0.47f);
	glBegin(GL_TRIANGLES);
	glVertex2f(0.3933f, 0.0000f);
	glVertex2f(0.3573f, 0.1404f);
	glVertex2f(0.4292f, 0.1404f);
	glEnd();
	glColor3f(0.38f, 0.38f, 0.40f);
	glBegin(GL_TRIANGLE_FAN);
	glVertex2f(0.3933f, 0.4494f);
	glVertex2f(0.3573f, 0.1404f);
	glVertex2f(0.4292f, 0.1404f);
	glVertex2f(0.4494f, 0.2528f);
	glVertex2f(0.4809f, 0.4045f);
	glVertex2f(0.4809f, 0.9101f);
	glVertex2f(0.3056f, 0.9101f);
	glVertex2f(0.3056f, 0.4045f);
	glVertex2f(0.3371f, 0.2528f);
	glVertex2f(0.3573f, 0.1404f);
	glEnd();
	glColor3f(0.20f, 0.20f, 0.22f);
	glBegin(GL_LINE_STRIP);
	glVertex2f(0.3573f, 0.1404f);
	glVertex2f(0.3933f, 0.0000f);
	glVertex2f(0.4292f, 0.1404f);
	glVertex2f(0.4494f, 0.2528f);
	glVertex2f(0.4809f, 0.4045f);
	glVertex2f(0.4809f, 0.9101f);
	glVertex2f(0.3056f, 0.9101f);
	glVertex2f(0.3056f, 0.4045f);
	glVertex2f(0.3371f, 0.2528f);
	glVertex2f(0.3573f, 0.1404f);
	glEnd();
	glBegin(GL_LINES);
	glVertex2f(0.3573f, 0.1404f);
	glVertex2f(0.4292f, 0.1404f);
	glEnd();

	//inner dark spine panel (GL_TRIANGLE_FAN)
	glColor3f(0.30f, 0.30f, 0.32f);
	glBegin(GL_TRIANGLE_FAN);
	glVertex2f(0.3933f, 0.4831f);
	glVertex2f(0.3618f, 0.3090f);
	glVertex2f(0.3933f, 0.3258f);
	glVertex2f(0.4247f, 0.3090f);
	glVertex2f(0.4315f, 0.4944f);
	glVertex2f(0.4157f, 0.6348f);
	glVertex2f(0.3708f, 0.6348f);
	glVertex2f(0.3551f, 0.4944f);
	glVertex2f(0.3618f, 0.3090f);
	glEnd();
	glColor3f(0.20f, 0.20f, 0.22f);
	glBegin(GL_LINE_LOOP);
	glVertex2f(0.3618f, 0.3090f);
	glVertex2f(0.3933f, 0.3258f);
	glVertex2f(0.4247f, 0.3090f);
	glVertex2f(0.4315f, 0.4944f);
	glVertex2f(0.4157f, 0.6348f);
	glVertex2f(0.3708f, 0.6348f);
	glVertex2f(0.3551f, 0.4944f);
	glEnd();

	//cockpit canopy (light grey)
	glColor3f(0.80f, 0.80f, 0.82f);
	glBegin(GL_TRIANGLE_FAN);
	glVertex2f(0.3933f, 0.2135f);
	glVertex2f(0.3933f, 0.1438f);
	glVertex2f(0.4247f, 0.2135f);
	glVertex2f(0.4247f, 0.3090f);
	glVertex2f(0.3933f, 0.3258f);
	glVertex2f(0.3618f, 0.3090f);
	glVertex2f(0.3618f, 0.2135f);
	glVertex2f(0.3933f, 0.1438f);
	glEnd();
	glColor3f(0.20f, 0.20f, 0.22f);
	glBegin(GL_LINE_LOOP);
	glVertex2f(0.3933f, 0.1438f);
	glVertex2f(0.4247f, 0.2135f);
	glVertex2f(0.4247f, 0.3090f);
	glVertex2f(0.3933f, 0.3258f);
	glVertex2f(0.3618f, 0.3090f);
	glVertex2f(0.3618f, 0.2135f);
	glEnd();

	//vertical tail fin (GL_TRIANGLE_FAN)
	glColor3f(0.42f, 0.42f, 0.44f);
	glBegin(GL_TRIANGLE_FAN);
	glVertex2f(0.3933f, 0.7247f);
	glVertex2f(0.4045f, 0.8764f);
	glVertex2f(0.3933f, 1.0000f);
	glVertex2f(0.3820f, 0.8764f);
	glEnd();
	glColor3f(0.20f, 0.20f, 0.22f);
	glBegin(GL_LINE_LOOP);
	glVertex2f(0.3933f, 0.7247f);
	glVertex2f(0.4045f, 0.8764f);
	glVertex2f(0.3933f, 1.0000f);
	glVertex2f(0.3820f, 0.8764f);
	glEnd();

	//engine pods (GL_QUADS) and nozzles (half circles)
	glColor3f(0.30f, 0.30f, 0.32f);
	glBegin(GL_QUADS);
	glVertex2f(0.3213f, 0.8719f);
	glVertex2f(0.3775f, 0.8719f);
	glVertex2f(0.3775f, 0.9461f);
	glVertex2f(0.3213f, 0.9461f);
	glVertex2f(0.4090f, 0.8719f);
	glVertex2f(0.4652f, 0.8719f);
	glVertex2f(0.4652f, 0.9461f);
	glVertex2f(0.4090f, 0.9461f);
	glEnd();
	glColor3f(0.20f, 0.20f, 0.22f);
	glBegin(GL_LINE_LOOP);
	glVertex2f(0.3213f, 0.8719f);
	glVertex2f(0.3775f, 0.8719f);
	glVertex2f(0.3775f, 0.9461f);
	glVertex2f(0.3213f, 0.9461f);
	glEnd();
	glBegin(GL_LINE_LOOP);
	glVertex2f(0.4090f, 0.8719f);
	glVertex2f(0.4652f, 0.8719f);
	glVertex2f(0.4652f, 0.9461f);
	glVertex2f(0.4090f, 0.9461f);
	glEnd();
	glColor3f(0.18f, 0.18f, 0.20f);
	for (i = 0; i < 2; i++) {
		float cx = (i == 0) ? 0.3483f : 0.4382f;
		float cy = 0.9461f;
		float r = 0.0157f;
		glBegin(GL_TRIANGLE_FAN);
		glVertex2f(cx, cy);
		for (int j = 0; j <= 12; j++) {
			float t = PI * (float)j / 12.0f;
			glVertex2f(cx + r * cosf(t), cy + r * sinf(t));
		}
		glEnd();
	}

	//roundel on left wing (GL_TRIANGLE_FAN for disc, GL_LINE_LOOP for outline, GL_LINE_STRIP for star)
	glColor3f(0.78f, 0.78f, 0.80f);
	glBegin(GL_QUADS);
	glVertex2f(0.0798f, 0.7573f);
	glVertex2f(0.0989f, 0.7573f);
	glVertex2f(0.0989f, 0.7640f);
	glVertex2f(0.0798f, 0.7640f);
	glVertex2f(0.1371f, 0.7573f);
	glVertex2f(0.1562f, 0.7573f);
	glVertex2f(0.1562f, 0.7640f);
	glVertex2f(0.1371f, 0.7640f);
	glEnd();
	glBegin(GL_TRIANGLE_FAN);
	glVertex2f(0.1180f, 0.7607f);
	for (i = 0; i <= 24; i++) {
		float t = 2.0f * PI * (float)i / 24.0f;
		glVertex2f(0.1180f + 0.0191f * cosf(t), 0.7607f + 0.0191f * sinf(t));
	}
	glEnd();
	glColor3f(0.20f, 0.20f, 0.22f);
	glBegin(GL_LINE_LOOP);
	for (i = 0; i < 24; i++) {
		float t = 2.0f * PI * (float)i / 24.0f;
		glVertex2f(0.1180f + 0.0191f * cosf(t), 0.7607f + 0.0191f * sinf(t));
	}
	glEnd();
	//star (offsets are in the same 0..1 units)
	glColor3f(0.42f, 0.42f, 0.44f);
	glBegin(GL_TRIANGLE_FAN);
	glVertex2f(0.1180f, 0.7607f);
	glVertex2f(0.1180f + 0.0000f, 0.7607f - 0.0112f);
	glVertex2f(0.1180f + 0.0026f, 0.7607f - 0.0036f);
	glVertex2f(0.1180f + 0.0107f, 0.7607f - 0.0035f);
	glVertex2f(0.1180f + 0.0043f, 0.7607f + 0.0014f);
	glVertex2f(0.1180f + 0.0066f, 0.7607f + 0.0091f);
	glVertex2f(0.1180f + 0.0000f, 0.7607f + 0.0045f);
	glVertex2f(0.1180f - 0.0066f, 0.7607f + 0.0091f);
	glVertex2f(0.1180f - 0.0043f, 0.7607f + 0.0014f);
	glVertex2f(0.1180f - 0.0107f, 0.7607f - 0.0035f);
	glVertex2f(0.1180f - 0.0026f, 0.7607f - 0.0036f);
	glVertex2f(0.1180f + 0.0000f, 0.7607f - 0.0112f);
	glEnd();

	//"01" tail number on right wing (GL_LINE_LOOP for 0, GL_LINE_STRIP for 1)
	glColor3f(0.85f, 0.85f, 0.87f);
	glBegin(GL_LINE_LOOP);
	glVertex2f(0.6787f, 0.7629f);
	glVertex2f(0.6921f, 0.7629f);
	glVertex2f(0.6921f, 0.7876f);
	glVertex2f(0.6787f, 0.7876f);
	glEnd();
	glBegin(GL_LINE_STRIP);
	glVertex2f(0.6989f, 0.7708f);
	glVertex2f(0.7056f, 0.7640f);
	glVertex2f(0.7056f, 0.7876f);
	glEnd();

	glPopMatrix();
}

void uninitialise(void) {
	//code
	// //if exiting in full screen then first restore and then proceed
	if (bFullScreen == TRUE) {
		toggleFullScreen();
		bFullScreen = FALSE;
	}
	//first check the current context and if it is then unmake it 
	if (wglGetCurrentContext() == ghrc) {
		wglMakeCurrent(NULL, NULL);
	}
	//now destrot the rendering context
	if (ghrc != NULL) {
		wglDeleteContext(ghrc);
		ghrc = NULL;
	}
	//release the device context

	if (ghdc) {
		ReleaseDC(ghwnd, ghdc);
		ghdc = NULL;
	}
	//destroy window 
	if (ghwnd) {
		DestroyWindow(ghwnd);
		ghwnd = NULL;
	}
	//close log file
	if (gpFile) {
		fprintf(gpFile, "Program terminated successfully \n");
		fclose(gpFile);
		gpFile = NULL;
	}
}




//How to go for openGL from our stub code
//1.) ask OS to give its pixel format to match rendering requirements this will require device context too
// 2.) choose and select thta OS given pixel format to match our rendering requirements
//3.) use bridging API to create rendering context according to chosen pixel format and device context
//4.) make that rendering context as current rendering context for rendering
//5.) start rendering API calls