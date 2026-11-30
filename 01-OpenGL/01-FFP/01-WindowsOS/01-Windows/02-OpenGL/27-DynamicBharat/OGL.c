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


//plane path : the middle plane moves along y = 0 and its x (planeS) drives the top and bottom planes too
#define PLANE_START_X -1.75f
#define PLANE_MERGE_X -0.8f
#define PLANE_EXIT_X 0.8f
#define PLANE_END_X 1.75f
#define PLANE_SIDE_Y 1.25f
#define PLANE_SCALE 0.22f
#define PLANE_FORMATION_Y 0.24f //top and bottom planes fly this far above and below the middle plane
#define LETTER_SCALE 1.3f       //letter size (static Bharat letters are 1.0)
#define CAMERA_Z -2.7f          //how far the scene is pushed from the camera (smaller number = closer = bigger)
#define PLANE_SPEED 0.0002f
#define LETTER_SPEED 0.00075f
#define FADE_SPEED 0.005f
#define LETTER_COUNT 6

//Dynamic Bharat state
float letterProgress[LETTER_COUNT] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }; //0 = outside the screen, 1 = at its place
float letterFade[LETTER_COUNT] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };     //tricolor quad alpha
int currentLetter = 0;
float planeS = PLANE_START_X;
float flameTime = 0.0f;

//final x of each letter (B H A R A T) and the place each one starts from, outside the screen
const float letterFinalX[LETTER_COUNT] = { -0.9625f, -0.6375f, -0.3125f, 0.0125f, 0.3375f, 0.6625f };
const float letterStartX[LETTER_COUNT] = { -2.6f, -2.4f, -2.4f, 2.4f, 2.4f, 2.6f };
const float letterStartY[LETTER_COUNT] = { 0.0f, 1.7f, -1.7f, 1.7f, -1.7f, 0.0f };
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
				
			}
			update();
			render();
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
	pfd.cStencilBits = 8; //stencil keeps the tricolor quad inside the letter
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

	//blending for the tricolor fade and the flames
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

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
	//variable declarations
	int i;
	//code
	flameTime = flameTime + 0.002f;

	//letters come in one after the other
	if (currentLetter < LETTER_COUNT) {
		letterProgress[currentLetter] = letterProgress[currentLetter] + LETTER_SPEED;
		if (letterProgress[currentLetter] >= 1.0f) {
			letterProgress[currentLetter] = 1.0f;
			currentLetter = currentLetter + 1;
		}
		return;
	}

	//all letters are in place : planes fly
	if (planeS < PLANE_END_X)
		planeS = planeS + PLANE_SPEED;

	//tricolor quad fades in on a letter once the planes have passed over it
	for (i = 0; i < LETTER_COUNT; i++) {
		if (planeS > (letterFinalX[i] + 0.15f) * LETTER_SCALE && letterFade[i] < 1.0f) {
			letterFade[i] = letterFade[i] + FADE_SPEED;
			if (letterFade[i] > 1.0f)
				letterFade[i] = 1.0f;
		}
	}
}

//point on a cubic bezier curve
float bezier(float p0, float p1, float p2, float p3, float u) {
	//code
	float v = 1.0f - u;
	return (v * v * v * p0 + 3.0f * u * v * v * p1 + 3.0f * u * u * v * p2 + u * u * u * p3);
}

//position of a plane for a given planeS : which = 0 top, 1 middle, 2 bottom
void getPlanePosition(int which, float s, float* px, float* py) {
	//variable declarations
	float side = 0.0f;
	float u;
	//code
	if (which == 0)
		side = 1.0f;
	else if (which == 2)
		side = -1.0f;

	*px = s;
	*py = 0.0f;
	if (side != 0.0f)
		*py = side * PLANE_FORMATION_Y; //three separate planes in formation
	if (side == 0.0f)
		return;

	if (s < PLANE_MERGE_X) {
		//curve from the left corner to the middle line
		u = (s - PLANE_START_X) / (PLANE_MERGE_X - PLANE_START_X);
		if (u < 0.0f)
			u = 0.0f;
		*px = bezier(PLANE_START_X, PLANE_START_X + 0.5f, PLANE_MERGE_X - 0.3f, PLANE_MERGE_X, u);
		*py = side * bezier(PLANE_SIDE_Y, PLANE_SIDE_Y, PLANE_FORMATION_Y, PLANE_FORMATION_Y, u);
	}
	else if (s > PLANE_EXIT_X) {
		//curve from the middle line to the right corner
		u = (s - PLANE_EXIT_X) / (PLANE_END_X - PLANE_EXIT_X);
		if (u > 1.0f)
			u = 1.0f;
		*px = bezier(PLANE_EXIT_X, PLANE_EXIT_X + 0.3f, PLANE_END_X - 0.5f, PLANE_END_X, u);
		*py = side * bezier(PLANE_FORMATION_Y, PLANE_FORMATION_Y, PLANE_SIDE_Y, PLANE_SIDE_Y, u);
	}
}

//letter drawn in grey, then the tricolor quad is blended in over it (stencil keeps the quad inside the letter)
void drawLetter(void (*shape)(void), float fade) {
	//code
	glColor3f(0.5f, 0.5f, 0.5f);
	shape();

	if (fade <= 0.0f)
		return;

	//mark the letter in the stencil buffer
	glClear(GL_STENCIL_BUFFER_BIT);
	glEnable(GL_STENCIL_TEST);
	glStencilFunc(GL_ALWAYS, 1, 1);
	glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
	glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);
	shape();
	glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);

	//tricolor quad : saffron (top) -> white (centre) -> green (bottom), only where the letter is
	glStencilFunc(GL_EQUAL, 1, 1);
	glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP);
	glBegin(GL_QUADS);
	glColor4f(1.0f, 0.6f, 0.2f, fade);
	glVertex2f(0.0f, 0.25f);
	glColor4f(1.0f, 0.6f, 0.2f, fade);
	glVertex2f(0.3f, 0.25f);
	glColor4f(1.0f, 1.0f, 1.0f, fade);
	glVertex2f(0.3f, 0.0f);
	glColor4f(1.0f, 1.0f, 1.0f, fade);
	glVertex2f(0.0f, 0.0f);

	glColor4f(1.0f, 1.0f, 1.0f, fade);
	glVertex2f(0.0f, 0.0f);
	glColor4f(1.0f, 1.0f, 1.0f, fade);
	glVertex2f(0.3f, 0.0f);
	glColor4f(0.0745f, 0.5333f, 0.0314f, fade);
	glVertex2f(0.3f, -0.25f);
	glColor4f(0.0745f, 0.5333f, 0.0314f, fade);
	glVertex2f(0.0f, -0.25f);
	glEnd();
	glDisable(GL_STENCIL_TEST);
}

void render(void) {
	//function declarations
	void shapeB(void);
	void shapeH(void);
	void shapeA(void);
	void shapeR(void);
	void shapeT(void);
	void drawLetter(void (*)(void), float);
	void getPlanePosition(int, float, float*, float*);
	void drawJet(float, float, float, float, int);
	//variable declarations
	void (*shapes[LETTER_COUNT])(void) = { shapeB, shapeH, shapeA, shapeR, shapeA, shapeT };
	const float PI = 3.14159265f;
	int i;
	int plane;
	float e;
	float x;
	float y;
	float x2;
	float y2;
	float angle;
	//code
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	glTranslatef(0.0f, 0.0f, CAMERA_Z);

	//letters : B H A R A T
	for (i = 0; i < LETTER_COUNT; i++) {
		e = letterProgress[i] * letterProgress[i] * (3.0f - 2.0f * letterProgress[i]); //smooth step
		x = letterStartX[i] + (letterFinalX[i] * LETTER_SCALE - letterStartX[i]) * e;
		y = letterStartY[i] - letterStartY[i] * e;
		glPushMatrix();
		glTranslatef(x, y, 0.0f);
		glScalef(LETTER_SCALE, LETTER_SCALE, 1.0f);
		drawLetter(shapes[i], letterFade[i]);
		glPopMatrix();
	}

	//planes : bottom, top, then middle on top of them
	if (currentLetter >= LETTER_COUNT && planeS < PLANE_END_X) {
		for (i = 0; i < 3; i++) {
			plane = (i == 0) ? 2 : ((i == 1) ? 0 : 1);
			getPlanePosition(plane, planeS, &x, &y);
			getPlanePosition(plane, planeS + 0.01f, &x2, &y2);
			angle = atan2f(y2 - y, x2 - x) * 180.0f / PI;
			drawJet(x, y, angle, PLANE_SCALE, plane);
		}
	}

	//do double buffering
	SwapBuffers(ghdc);
}

void shapeB(void)
{
	glBegin(GL_QUADS);

	//spine
	glVertex2f(0.0f, 0.25f);
	glVertex2f(0.075f, 0.25f);
	glVertex2f(0.075f, -0.25f);
	glVertex2f(0.0f, -0.25f);

	//top bar
	glVertex2f(0.075f, 0.25f);
	glVertex2f(0.25f, 0.25f);
	glVertex2f(0.25f, 0.175f);
	glVertex2f(0.075f, 0.175f);

	//top right chamfer
	glVertex2f(0.25f, 0.25f);
	glVertex2f(0.3f, 0.2f);
	glVertex2f(0.3f, 0.175f);
	glVertex2f(0.25f, 0.175f);

	//upper bowl stem
	glVertex2f(0.225f, 0.175f);
	glVertex2f(0.3f, 0.175f);
	glVertex2f(0.3f, 0.0375f);
	glVertex2f(0.225f, 0.0375f);

	//upper waist chamfer
	glVertex2f(0.225f, 0.0375f);
	glVertex2f(0.3f, 0.0375f);
	glVertex2f(0.27f, 0.0f);
	glVertex2f(0.225f, 0.0f);

	//middle bar
	glVertex2f(0.075f, 0.0375f);
	glVertex2f(0.225f, 0.0375f);
	glVertex2f(0.225f, -0.0375f);
	glVertex2f(0.075f, -0.0375f);

	//lower waist chamfer
	glVertex2f(0.225f, 0.0f);
	glVertex2f(0.27f, 0.0f);
	glVertex2f(0.3f, -0.0375f);
	glVertex2f(0.225f, -0.0375f);

	//lower bowl stem
	glVertex2f(0.225f, -0.0375f);
	glVertex2f(0.3f, -0.0375f);
	glVertex2f(0.3f, -0.175f);
	glVertex2f(0.225f, -0.175f);

	//bottom bar
	glVertex2f(0.075f, -0.175f);
	glVertex2f(0.25f, -0.175f);
	glVertex2f(0.25f, -0.25f);
	glVertex2f(0.075f, -0.25f);

	//bottom right chamfer
	glVertex2f(0.25f, -0.175f);
	glVertex2f(0.3f, -0.175f);
	glVertex2f(0.3f, -0.2f);
	glVertex2f(0.25f, -0.25f);

	glEnd();
}

void shapeH(void)
{
	glBegin(GL_QUADS);

	//left stem
	glVertex2f(0.0f, 0.25f);
	glVertex2f(0.075f, 0.25f);
	glVertex2f(0.075f, -0.25f);
	glVertex2f(0.0f, -0.25f);

	//right stem
	glVertex2f(0.225f, 0.25f);
	glVertex2f(0.3f, 0.25f);
	glVertex2f(0.3f, -0.25f);
	glVertex2f(0.225f, -0.25f);

	//cross bar
	glVertex2f(0.075f, 0.0375f);
	glVertex2f(0.225f, 0.0375f);
	glVertex2f(0.225f, -0.0375f);
	glVertex2f(0.075f, -0.0375f);

	glEnd();
}

void shapeA(void)
{
	glBegin(GL_QUADS);

	//left leg
	glVertex2f(0.0f, 0.2f);
	glVertex2f(0.075f, 0.2f);
	glVertex2f(0.075f, -0.25f);
	glVertex2f(0.0f, -0.25f);

	//left top chamfer
	glVertex2f(0.0f, 0.2f);
	glVertex2f(0.05f, 0.25f);
	glVertex2f(0.075f, 0.25f);
	glVertex2f(0.075f, 0.2f);

	//top bar
	glVertex2f(0.075f, 0.25f);
	glVertex2f(0.225f, 0.25f);
	glVertex2f(0.225f, 0.175f);
	glVertex2f(0.075f, 0.175f);

	//right top chamfer
	glVertex2f(0.225f, 0.25f);
	glVertex2f(0.25f, 0.25f);
	glVertex2f(0.3f, 0.2f);
	glVertex2f(0.225f, 0.2f);

	//right leg
	glVertex2f(0.225f, 0.2f);
	glVertex2f(0.3f, 0.2f);
	glVertex2f(0.3f, -0.25f);
	glVertex2f(0.225f, -0.25f);

	//cross bar
	glVertex2f(0.075f, 0.0375f);
	glVertex2f(0.225f, 0.0375f);
	glVertex2f(0.225f, -0.0375f);
	glVertex2f(0.075f, -0.0375f);

	glEnd();
}

void shapeR(void)
{
	glBegin(GL_QUADS);

	//spine
	glVertex2f(0.0f, 0.25f);
	glVertex2f(0.075f, 0.25f);
	glVertex2f(0.075f, -0.25f);
	glVertex2f(0.0f, -0.25f);

	//top bar
	glVertex2f(0.075f, 0.25f);
	glVertex2f(0.25f, 0.25f);
	glVertex2f(0.25f, 0.175f);
	glVertex2f(0.075f, 0.175f);

	//top right chamfer
	glVertex2f(0.25f, 0.25f);
	glVertex2f(0.3f, 0.2f);
	glVertex2f(0.3f, 0.175f);
	glVertex2f(0.25f, 0.175f);

	//bowl stem
	glVertex2f(0.225f, 0.175f);
	glVertex2f(0.3f, 0.175f);
	glVertex2f(0.3f, 0.0375f);
	glVertex2f(0.225f, 0.0375f);

	//middle bar
	glVertex2f(0.075f, 0.0375f);
	glVertex2f(0.225f, 0.0375f);
	glVertex2f(0.225f, -0.0375f);
	glVertex2f(0.075f, -0.0375f);

	//bowl bottom chamfer (waist)
	glVertex2f(0.225f, 0.0375f);
	glVertex2f(0.3f, 0.0375f);
	glVertex2f(0.2625f, -0.0375f);
	glVertex2f(0.225f, -0.0375f);

	//slanted leg (constant 0.075 width)
	glVertex2f(0.1875f, -0.0375f);
	glVertex2f(0.2625f, -0.0375f);
	glVertex2f(0.3f, -0.25f);
	glVertex2f(0.225f, -0.25f);

	glEnd();
}

void shapeT(void)
{
	glBegin(GL_QUADS);

	//top bar
	glVertex2f(0.0f, 0.25f);
	glVertex2f(0.3f, 0.25f);
	glVertex2f(0.3f, 0.175f);
	glVertex2f(0.0f, 0.175f);

	//stem
	glVertex2f(0.1125f, 0.175f);
	glVertex2f(0.1875f, 0.175f);
	glVertex2f(0.1875f, -0.25f);
	glVertex2f(0.1125f, -0.25f);

	glEnd();
}

//flame behind the engine nozzles (orange for top, white for middle, green for bottom plane)
void drawFlame(int flameIndex) {
	//variable declarations
	const float flameColor[3][3] = { { 1.0f, 0.55f, 0.1f }, { 1.0f, 1.0f, 1.0f }, { 0.1f, 0.75f, 0.1f } };
	int i;
	float cx;
	float length;
	float coreR;
	float coreG;
	float coreB;
	//code
	coreR = (flameColor[flameIndex][0] + 1.0f) * 0.5f;
	coreG = (flameColor[flameIndex][1] + 1.0f) * 0.5f;
	coreB = (flameColor[flameIndex][2] + 1.0f) * 0.5f;
	for (i = 0; i < 2; i++) {
		cx = (i == 0) ? 0.3483f : 0.4382f;
		length = 0.30f + 0.06f * sinf(flameTime + (float)i * 1.7f);

		//outer flame
		glBegin(GL_TRIANGLES);
		glColor4f(flameColor[flameIndex][0], flameColor[flameIndex][1], flameColor[flameIndex][2], 0.9f);
		glVertex2f(cx - 0.022f, 0.9461f);
		glColor4f(flameColor[flameIndex][0], flameColor[flameIndex][1], flameColor[flameIndex][2], 0.9f);
		glVertex2f(cx + 0.022f, 0.9461f);
		glColor4f(flameColor[flameIndex][0], flameColor[flameIndex][1], flameColor[flameIndex][2], 0.0f);
		glVertex2f(cx, 0.9461f + length);
		glEnd();

		//inner core
		glBegin(GL_TRIANGLES);
		glColor4f(coreR, coreG, coreB, 1.0f);
		glVertex2f(cx - 0.011f, 0.9461f);
		glColor4f(coreR, coreG, coreB, 1.0f);
		glVertex2f(cx + 0.011f, 0.9461f);
		glColor4f(coreR, coreG, coreB, 0.0f);
		glVertex2f(cx, 0.9461f + length * 0.55f);
		glEnd();
	}
}

//Fighter jet (top view) pointing towards right side
//All vertices are in 0..1 space: x = (pixel_x - 650) / 890, y = (pixel_y - 100) / 890
//(nose at y = 0, tail at y = 1, left wingtip at x = 0). The matrix below sizes and turns the jet
void drawJet(float posX, float posY, float angle, float scale, int flameIndex) {
	//variable declarations
	int i;
	const float PI = 3.14159265f;
	//code
	glPushMatrix();
	glTranslatef(posX, posY, 0.0f);        //place the jet in the scene (camera distance is already applied in render)
	glRotatef(angle, 0.0f, 0.0f, 1.0f);    //turn the jet along its path
	glScalef(scale, scale, 1.0f);          //jet size (0..1 space -> OpenGL units)
	glRotatef(90.0f, 0.0f, 0.0f, 1.0f);    //turn nose from top to right side
	glTranslatef(-0.3933f, -0.5f, 0.0f);   //centre of the jet in 0..1 space
	glLineWidth(1.5f);
	drawFlame(flameIndex);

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
	//IAF insignia : concentric circles (orange outer, white middle, green centre)
	glColor3f(1.0f, 0.6f, 0.2f);
	glBegin(GL_TRIANGLE_FAN);
	glVertex2f(0.1180f, 0.7607f);
	for (i = 0; i <= 24; i++) {
		float t = 2.0f * PI * (float)i / 24.0f;
		glVertex2f(0.1180f + 0.045f * cosf(t), 0.7607f + 0.045f * sinf(t));
	}
	glEnd();
	glColor3f(1.0f, 1.0f, 1.0f);
	glBegin(GL_TRIANGLE_FAN);
	glVertex2f(0.1180f, 0.7607f);
	for (i = 0; i <= 24; i++) {
		float t = 2.0f * PI * (float)i / 24.0f;
		glVertex2f(0.1180f + 0.030f * cosf(t), 0.7607f + 0.030f * sinf(t));
	}
	glEnd();
	glColor3f(0.0745f, 0.5333f, 0.0314f);
	glBegin(GL_TRIANGLE_FAN);
	glVertex2f(0.1180f, 0.7607f);
	for (i = 0; i <= 24; i++) {
		float t = 2.0f * PI * (float)i / 24.0f;
		glVertex2f(0.1180f + 0.015f * cosf(t), 0.7607f + 0.015f * sinf(t));
	}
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