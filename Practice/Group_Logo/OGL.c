//Header Files
#include <stdio.h> //for file I/O
#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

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

//logo "pixels" : every pixel is one coloured quad
typedef struct {
	float x, y;    //bottom-left corner in world units
	float size;    //edge length of the quad
	float r, g, b;
	BOOL fade;     //TRUE : alpha follows gTextAlpha
} PIXEL;

#define MAX_PIXELS 1024
PIXEL gPixels[MAX_PIXELS];
int gPixelCount = 0;

//text fade animation
#define FADE_SPEED 0.6f      //alpha change per second
float gTextAlpha = 0.0f;     //0 = invisible, 1 = fully visible
float gFadeDir = 1.0f;       //+1 fading in, -1 fading out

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
	if (iResult != 0){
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
		if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)){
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
	case WM_RBUTTONDOWN :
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

//---------------- logo pixel data ----------------
#define PIXEL_SIZE 0.07f       //rainbow pixel size
#define TEXT_PIXEL_SIZE 0.04f //text pixel size

void addPixel(float x, float y, float size, float r, float g, float b, BOOL fade) {
	if (gPixelCount >= MAX_PIXELS)
		return;
	gPixels[gPixelCount].x = x;
	gPixels[gPixelCount].y = y;
	gPixels[gPixelCount].size = size;
	gPixels[gPixelCount].r = r;
	gPixels[gPixelCount].g = g;
	gPixels[gPixelCount].b = b;
	gPixels[gPixelCount].fade = fade;
	gPixelCount++;
}

//rainbow colours, outer band first
static const float gRainbow[6][3] = {
	{ 0.89f, 0.20f, 0.15f }, //red
	{ 0.96f, 0.52f, 0.13f }, //orange
	{ 0.99f, 0.80f, 0.17f }, //yellow
	{ 0.35f, 0.68f, 0.28f }, //green
	{ 0.25f, 0.55f, 0.90f }, //blue
	{ 0.45f, 0.25f, 0.65f }  //purple
};

void buildRainbow(void) {
	const int outerR = 9;   //outer radius in pixels, one band is one pixel thick
	const int bands = 6;
	const int legRows = 4;  //straight rows below the arch centre
	int gx, gy;

	for (gy = -legRows; gy < outerR; gy++) {
		for (gx = -outerR; gx < outerR; gx++) {
			float cx = gx + 0.5f;
			float cy = gy + 0.5f;
			//above the centre line it is a circle, below it the legs go straight down
			float d = (gy >= 0) ? sqrtf(cx * cx + cy * cy) : fabsf(cx);
			int band = (int)floorf(outerR - d);
			if (band >= 0 && band < bands)
				addPixel(gx * PIXEL_SIZE, gy * PIXEL_SIZE, PIXEL_SIZE,
					gRainbow[band][0], gRainbow[band][1], gRainbow[band][2], FALSE);
		}
	}

	//stray pixels floating around the arch : grid x, grid y, colour index
	{
		static const int strays[][3] = {
			{ -10, 7, 1 }, { -9, 5, 1 }, { 8, 8, 4 }, { 6, 10, 5 }, { 10, 5, 4 }, { 11, 1, 5 }
		};
		int i;
		for (i = 0; i < (int)(sizeof(strays) / sizeof(strays[0])); i++)
			addPixel(strays[i][0] * PIXEL_SIZE, strays[i][1] * PIXEL_SIZE, PIXEL_SIZE,
				gRainbow[strays[i][2]][0], gRainbow[strays[i][2]][1], gRainbow[strays[i][2]][2], FALSE);
	}
}

//5x7 glyphs, only the letters we need for now
const char* getGlyph(char c) {
	switch (c) {
	case 'R': return "XXXX." "X...X" "X...X" "XXXX." "X.X.." "X..X." "X...X";
	case 'E': return "XXXXX" "X...." "X...." "XXXX." "X...." "X...." "XXXXX";
	case 'N': return "X...X" "XX..X" "X.X.X" "X.X.X" "X..XX" "X...X" "X...X";
	case 'D': return "XXXX." "X...X" "X...X" "X...X" "X...X" "X...X" "XXXX.";
	case 'T': return "XXXXX" "..X.." "..X.." "..X.." "..X.." "..X.." "..X..";
	case '7': return "XXXXX" "....X" "...X." "..X.." ".X..." ".X..." ".X...";
	default:  return NULL; //space or unknown
	}
}

void buildText(const char* text, float topY, float size, float r, float g, float b) {
	int len = (int)strlen(text);
	float startX = -(len * 6 - 1) * size * 0.5f; //5 columns + 1 gap per letter, centred
	int i, row, col;

	for (i = 0; i < len; i++) {
		const char* glyph = getGlyph(text[i]);
		if (glyph == NULL)
			continue;
		for (row = 0; row < 7; row++)
			for (col = 0; col < 5; col++)
				if (glyph[row * 5 + col] == 'X')
					addPixel(startX + (i * 6 + col) * size, topY - (row + 1) * size, size, r, g, b, TRUE);
	}
}

void buildLogo(void) {
	gPixelCount = 0;
	buildRainbow();
	buildText("RENDER", -0.38f, TEXT_PIXEL_SIZE, 0.10f, 0.17f, 0.35f); //navy
}

int initialise(void) {
	//function declarations
	void resize(int, int);
	void buildLogo(void);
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

	//clear screen to the cream background of the logo
	glClearColor(0.96f, 0.94f, 0.88f, 1.0f);

	//alpha blending for the text fade
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	buildLogo();

	//warmup resize call
	resize(WIN_WIDTH, WIN_HEIGHT);


	return 0;
}

void update(void) {
	//code
	//time based so the speed is the same on any refresh rate
	static DWORD lastTick = 0;
	DWORD now = GetTickCount();
	float dt = (lastTick == 0) ? 0.0f : (now - lastTick) / 1000.0f;
	lastTick = now;
	if (dt > 0.1f) //e.g. after the window was unfocused, do not jump
		dt = 0.1f;

	//fade the text in, then out, then in again
	gTextAlpha += gFadeDir * FADE_SPEED * dt;
	if (gTextAlpha >= 1.0f) {
		gTextAlpha = 1.0f;
		gFadeDir = -1.0f;
	}
	else if (gTextAlpha <= 0.0f) {
		gTextAlpha = 0.0f;
		gFadeDir = 1.0f;
	}
}

void render(void)
{
	glClear(GL_COLOR_BUFFER_BIT);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	glTranslatef(0.0f, 0.0f, -3.0f);

	glBegin(GL_QUADS);
	for (int i = 0; i < gPixelCount; i++) {
		float x = gPixels[i].x;
		float y = gPixels[i].y;
		float s = gPixels[i].size;
		glColor4f(gPixels[i].r, gPixels[i].g, gPixels[i].b, gPixels[i].fade ? gTextAlpha : 1.0f);
		glVertex3f(x, y, 0.0f);
		glVertex3f(x + s, y, 0.0f);
		glVertex3f(x + s, y + s, 0.0f);
		glVertex3f(x, y + s, 0.0f);
	}
	glEnd();

	SwapBuffers(ghdc);
}



void uninitialise(void) {
	//code
	// //if exiting in full screen then first restore and then proceed
	if (bFullScreen == TRUE){
		toggleFullScreen();
		bFullScreen = FALSE;
	}
	//first check the current context and if it is then unmake it 
	if (wglGetCurrentContext() == ghrc){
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