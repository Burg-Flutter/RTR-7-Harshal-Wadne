//Header Files
#include <stdio.h> //for file I/O
#include <windows.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
//open gl related header files 
#include <gl/GL.h>
#include <gl/glu.h>
#include "OGL.h"
//link with opengl import library
#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "GLU32.lib")
extern void drawAshram(void);
extern void RoadOfAashram(void);
extern void drawTree(void);
extern void MorningBackgroud(void);
extern void EveningBackground(void);
extern void drawPond(void);
extern void drawFlowerBed(void);
extern void drawTent(void);
extern void suj_drawPersonWithFlower(void);
extern void renderCar(void);
extern void PrasadHappyBirthdayPerson(void);
extern void renderPerson(float, float, float);
extern void drawBirthdayBoy(void);
extern void drawStreetLight(void);
extern void renderCake(float, float, float, float);
extern void renderCandle(float, float, float);
extern void renderBalloon(float, float, float, float, float, float);
void suj_TechnologiesSlide(void);
void suj_TeamSlide(void);
void suj_GuidesSlide(void);
void suj_IgnitedSlide(void);

#define GL_CONSTANT_ALPHA 0x8003
#define GL_ONE_MINUS_CONSTANT_ALPHA 0x8004
typedef void (APIENTRY* PFNGLBLENDCOLORPROC)(GLclampf, GLclampf, GLclampf, GLclampf);
PFNGLBLENDCOLORPROC pglBlendColor = NULL;


//macros
#define WIN_WIDTH 800
#define WIN_HEIGHT 600

//Global function declarations
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM); //not called anywhere in code it is called by system/loader //all are typedef not macros
void drawMorningPerson(int, float, float);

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
//FLOAT AashramMove = -2.0f;
FLOAT FadeInValue = 1.0f;
int allRendered = 0;
FLOAT carMove = -1.9f;
int carPhase = 0;
FLOAT personAlpha = 1.0f;
FLOAT sagarX = 0.0f;
FLOAT hemantX = 1.0f;
FLOAT srinivasX = 1.2f;
FLOAT morningT = 0.0f;
int morningWait = 0;
int morningEndHold = 0;

//credits slides (scenes after the morning scene, which is allRendered == 4)
#define SCENE_TECH 5
#define SCENE_TEAM 6
#define SCENE_GUIDES 7
#define SCENE_IGNITED 8

//placeholder technologies, edit these later
static const char* kTechnologies[3] = {
	"OPENGL (FIXED FUNCTION)",
	"C LANGUAGE",
	"WIN32 API"
};
BOOL startFading = FALSE;
GLuint base = 0;
GLuint baseSmall = 0;
int winWidth = WIN_WIDTH;
int winHeight = WIN_HEIGHT;
int charWidth[96];
int charWidthSmall[96];
int capHeight = 0;
int capHeightSmall = 0;
GLuint baseTiny = 0;
int charWidthTiny[96];
int capHeightTiny = 0;
GLuint baseMedium = 0;
int charWidthMedium[96];
int capHeightMedium = 0;
GLuint baseBody = 0;
int charWidthBody[96];
int capHeightBody = 0;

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
		TEXT("PRASAD BIRTHDAY"),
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
	ShowWindow(hwnd, SW_SHOWMAXIMIZED);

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

	winWidth = width;
	winHeight = height;

	glViewport(0, 0, (GLsizei)width, (GLsizei)height);
	// perspective projection
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(45.0f, (GLfloat)width / (GLfloat)height, 0.1f, 100.0f); //45.0f ha angle ahe first parameter,

}

int initialise(void) {
	//function declarations
	void resize(int, int);
	void FadeIn(void);
	void EveningBackground(void);
	void MorningBackgroud(void);
	void drawGroundRidges(void);
	GLvoid BuildFont(GLvoid);
	void suj_AstromedicompText(void);
	void suj_RenderText(void);
	void suj_GroupText(void);
	void suj_PresentsText(void);
	void suj_BirthdayText(void);
	void suj_DemoText(void);
	void suj_Happy(void);
	void suj_Birthday(void);
	void suj_PRASAD(void);
	void drawBirthdayBanner(void);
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

	//Note : Rasterizer usually @D monitor madhi #D goshti dakhvaycha kaam karto 

	//enable depth
	glShadeModel(GL_SMOOTH);
	glClearDepth(1.0f); //majha depth buffer madhlya saglya bit cha value majha 1 kr
	glEnable(GL_DEPTH_TEST); //sagle depth 1 rahune karan depth vegrya asu shaktat so tya sati ha call 
	glDepthFunc(GL_LEQUAL); //lessthan equal manjhe majha depth buffer madhi sagle 1 bhr ani nantr test kr less than equal to 1 kr 
	glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);

	//clear screen color to black for triangle
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

	pglBlendColor = (PFNGLBLENDCOLORPROC)wglGetProcAddress("glBlendColor");

	BuildFont();

	//warmup resize call
	resize(WIN_WIDTH, WIN_HEIGHT);


	return 0;
}

void update(void)
{
	float t;

	if (startFading == FALSE)
	{
		if (FadeInValue > 0.0f)
		{
			FadeInValue -= 0.0008f;
		}
		else
		{
			FadeInValue = 0.0f;
			if (allRendered < 3 || (allRendered >= SCENE_TECH && allRendered < SCENE_IGNITED))
			{
				startFading = TRUE;
			}
			else if (allRendered == 3)
			{
				if (carPhase == 0)
				{
					carMove += 0.0006f;
					t = (carMove + 1.9f) / 4.1f;
					sagarX = 0.0f + (1.0f - 0.0f) * t;
					hemantX = 1.0f + (-0.9f - 1.0f) * t;
					srinivasX = 1.2f + (-1.3f - 1.2f) * t;
					if (carMove >= 2.2f)
					{
						carPhase = 1;
					}
				}
				else if (carPhase == 1)
				{
					carMove -= 0.0006f;
					t = (2.2f - carMove) / 2.2f;
					sagarX = 1.0f + (0.15f - 1.0f) * t;
					hemantX = -0.9f + (-0.15f + 0.9f) * t;
					srinivasX = -1.3f + (0.0f + 1.3f) * t;
					if (carMove <= 0.0f)
					{
						carMove = 0.0f;
						carPhase = 2;
					}
				}
				else if (carPhase == 2)
				{
					personAlpha -= 0.006f;
					if (personAlpha <= 0.0f)
					{
						personAlpha = 0.0f;
						carPhase = 3;
					}
				}
				else
				{
					carMove -= 0.0006f;
					if (carMove <= -2.2f)
					{
						startFading = TRUE;
					}
				}
			}
			else if (allRendered == 4)
			{
				if (morningWait < 1250)
				{
					morningWait++;
				}
				else if (morningT < 1.0f)
				{
					morningT += 0.0003f;
					if (morningT > 1.0f)
					{
						morningT = 1.0f;
					}
				}
				else if (morningEndHold < 600)
				{
					morningEndHold++;
				}
				else
				{
					startFading = TRUE;
				}
			}
		}
	}
	else
	{
		if (FadeInValue < 1.0f)
		{
			FadeInValue += 0.0008f;
		}
		else
		{
			FadeInValue = 1.0f;
			startFading = FALSE;
			allRendered++;
		}
	}
}

void render(void)
{
	float u;
	float x3;
	float y3;
	float cs;

	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	if (allRendered < 3 || allRendered >= SCENE_TECH)
	{
		glMatrixMode(GL_PROJECTION);
		glLoadIdentity();
	}
	else
	{
		resize(winWidth, winHeight);
	}

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	if (allRendered == 0)
	{
		suj_AstromedicompText();
	}
	else if (allRendered == 1)
	{
		suj_RenderText();
		suj_GroupText();
		suj_PresentsText();
	}
	else if (allRendered == 2)
	{
		suj_Happy();
		suj_Birthday();
		suj_PRASAD();
	}
	else if (allRendered == 3)
	{
		EveningBackground();
		//glTranslatef(1.0f, 0.0f, 0.0f);
		//glTranslatef(0.0f, 0.0f, -3.5f);
		glLoadIdentity();
		glTranslatef(0.4273f, -0.2414f, 0.0f);
		glScalef(0.7121f, 0.7121f, 0.6714f);
		drawTree();
		glLoadIdentity();
		glTranslatef(0.0f, 0.0f, 1.5f);
		glTranslatef(0.3f, -0.1f, 0.0f);
		glScalef(0.5f, 0.5f, 0.9f);
		glTranslatef(1.0f, 0.0f, 0.0f);
		glTranslatef(0.0f, 0.0f, -3.5f);
		RoadOfAashram();
		glLoadIdentity();
		drawAshram();

		glLoadIdentity();
		glTranslatef(-1.4f, -0.72f, -2.3f);
		glScalef(0.7f, 0.7f, 1.0f);
		drawStreetLight();

		glLoadIdentity();
		glTranslatef(-0.85f, -0.72f, -2.3f);
		glScalef(0.7f, 0.7f, 1.0f);
		drawStreetLight();

		glLoadIdentity();
		glTranslatef(0.85f, -0.72f, -2.3f);
		glScalef(-0.7f, 0.7f, 1.0f);
		drawStreetLight();

		glDisable(GL_DEPTH_TEST);

		if (personAlpha > 0.0f)
		{
			if (personAlpha < 1.0f && pglBlendColor != NULL)
			{
				glEnable(GL_BLEND);
				glBlendFunc(GL_CONSTANT_ALPHA, GL_ONE_MINUS_CONSTANT_ALPHA);
				pglBlendColor(0.0f, 0.0f, 0.0f, personAlpha);
			}

			glLoadIdentity();
			glTranslatef(sagarX, -0.511f, -2.3f);
			glScalef(0.19f, 0.19f, 1.0f);
			renderPerson(0.0f, 0.0f, 100.0f);

			glLoadIdentity();
			glTranslatef(hemantX, -0.579f, -2.3f);
			glScalef(0.16f, 0.16f, 1.0f);
			PrasadHappyBirthdayPerson();

			glLoadIdentity();
			glTranslatef(srinivasX, -0.5825f, -2.3f);
			glScalef(0.25f, 0.25f, 1.0f);
			suj_drawPersonWithFlower();

			glDisable(GL_BLEND);
		}

		glLoadIdentity();
		glTranslatef(0.0f, 0.0f, -2.3f);
		glTranslatef(carMove, -0.6f, 0.0f);
		if (carPhase != 0)
		{
			glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
		}
		glScalef(0.5f, 0.5f, 0.9f);
		renderCar();

		glEnable(GL_DEPTH_TEST);
	}
	else if (allRendered == 4)
	{
		MorningBackgroud();
		drawPond();
		drawFlowerBed();
		glLoadIdentity();
		drawTent();
		glTranslatef(1.2f, 1.0f, -2.0f);
		drawTree();
		glTranslatef(-3.2f, 0.0f, 0.0f);
		drawTree();
		glTranslatef(0.7f, 0.1f, 0.0f);
		glScalef(0.5f, 0.5f, 0.5f);
		drawTree();

		drawBirthdayBanner();

		glLoadIdentity();
		glTranslatef(-0.70f, 0.235f, -1.3f);
		glScalef(-0.11f, 0.11f, 1.0f);
		renderCar();

		drawMorningPerson(2, 0.70f + (0.37f - 0.70f) * morningT, 0.17f + (-0.12f - 0.17f) * morningT);
		drawMorningPerson(1, 0.05f + (0.12f - 0.05f) * morningT, 0.25f + (-0.12f - 0.25f) * morningT);
		if (morningT < 0.4768f)
		{
			u = morningT / 0.4768f;
			x3 = -0.74f + (-0.339f + 0.74f) * u;
			y3 = 0.16f;
		}
		else
		{
			u = (morningT - 0.4768f) / (1.0f - 0.4768f);
			x3 = -0.339f + (0.0f + 0.339f) * u;
			y3 = 0.16f + (-0.12f - 0.16f) * u;
		}
		drawMorningPerson(0, x3, y3);

		glLoadIdentity();
		glTranslatef(0.25f, -0.2f, -1.3f);
		glScalef(0.15f, 0.15f, 1.0f);
		drawBirthdayBoy();

		cs = 0.25f + (0.32f - 0.25f) * morningT;
		glLoadIdentity();
		glTranslatef(0.55f + (0.20f - 0.55f) * morningT, -0.1025f + (-0.30f + 0.1025f) * morningT, -1.3f);
		glScalef(cs, cs, 1.0f);
		renderCake(0.0f, 0.0f, 100.0f, 0.1f);
		renderCandle(-0.01f, 0.5f, 100.0f);
		renderCandle(-0.09f, 0.32f, 80.0f);
		renderCandle(0.07f, 0.32f, 80.0f);
		renderCandle(-0.13f, 0.12f, 80.0f);
		renderCandle(0.11f, 0.12f, 80.0f);
		renderBalloon(-0.3f, 0.0f, 30.0f, 0.192f, 0.302f, 0.615f);
		renderBalloon(0.3f, 0.0f, 30.0f, 0.92f, 0.102f, 0.315f);
	}
	else if (allRendered == SCENE_TECH)
	{
		suj_TechnologiesSlide();
	}
	else if (allRendered == SCENE_TEAM)
	{
		suj_TeamSlide();
	}
	else if (allRendered == SCENE_GUIDES)
	{
		suj_GuidesSlide();
	}
	else if (allRendered == SCENE_IGNITED)
	{
		suj_IgnitedSlide();
	}

	FadeIn();

	SwapBuffers(ghdc);
}

void uninitialise(void) {
	GLvoid KillFont(GLvoid);
	//code
	// //if exiting in full screen then first restore and then proceed
	if (bFullScreen == TRUE) {
		toggleFullScreen();
		bFullScreen = FALSE;
	}
	KillFont();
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

void FadeIn(void)
{
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	glDisable(GL_DEPTH_TEST);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	glColor4f(0.0f, 0.0f, 0.0f, FadeInValue);

	glBegin(GL_QUADS);

	glVertex3f(1.0f, 1.0f, -1.0f);
	glVertex3f(-1.0f, 1.0f, -1.0f);
	glVertex3f(-1.0f, -1.0f, -1.0f);
	glVertex3f(1.0f, -1.0f, -1.0f);

	glEnd();

	glDisable(GL_BLEND);
	glEnable(GL_DEPTH_TEST);
}

GLvoid BuildFont(GLvoid)
{
	HFONT font;
	HFONT oldfont;
	TEXTMETRIC tm;

	base = glGenLists(96);
	font = CreateFont(-100,
		0,
		0,
		0,
		FW_BOLD,
		FALSE,
		FALSE,
		FALSE,
		ANSI_CHARSET,
		OUT_TT_PRECIS,
		CLIP_DEFAULT_PRECIS,
		ANTIALIASED_QUALITY,
		FF_DONTCARE | DEFAULT_PITCH,
		"Algerian"
	);

	oldfont = (HFONT)SelectObject(ghdc, font);
	wglUseFontBitmaps(ghdc, 32, 96, base);
	GetCharWidth32(ghdc, 32, 127, charWidth);
	GetTextMetrics(ghdc, &tm);
	capHeight = tm.tmAscent - tm.tmInternalLeading;
	SelectObject(ghdc, oldfont);
	DeleteObject(font);

	baseSmall = glGenLists(96);
	font = CreateFont(-50,
		0,
		0,
		0,
		FW_BOLD,
		FALSE,
		FALSE,
		FALSE,
		ANSI_CHARSET,
		OUT_TT_PRECIS,
		CLIP_DEFAULT_PRECIS,
		ANTIALIASED_QUALITY,
		FF_DONTCARE | DEFAULT_PITCH,
		"Algerian"
	);

	oldfont = (HFONT)SelectObject(ghdc, font);
	wglUseFontBitmaps(ghdc, 32, 96, baseSmall);
	GetCharWidth32(ghdc, 32, 127, charWidthSmall);
	GetTextMetrics(ghdc, &tm);
	capHeightSmall = tm.tmAscent - tm.tmInternalLeading;
	SelectObject(ghdc, oldfont);
	DeleteObject(font);

	baseTiny = glGenLists(96);
	font = CreateFont(-30,
		0,
		0,
		0,
		FW_BOLD,
		FALSE,
		FALSE,
		FALSE,
		ANSI_CHARSET,
		OUT_TT_PRECIS,
		CLIP_DEFAULT_PRECIS,
		ANTIALIASED_QUALITY,
		FF_DONTCARE | DEFAULT_PITCH,
		"Algerian"
	);

	oldfont = (HFONT)SelectObject(ghdc, font);
	wglUseFontBitmaps(ghdc, 32, 96, baseTiny);
	GetCharWidth32(ghdc, 32, 127, charWidthTiny);
	GetTextMetrics(ghdc, &tm);
	capHeightTiny = tm.tmAscent - tm.tmInternalLeading;
	SelectObject(ghdc, oldfont);
	DeleteObject(font);

	baseMedium = glGenLists(96);
	font = CreateFont(-75,
		0,
		0,
		0,
		FW_BOLD,
		FALSE,
		FALSE,
		FALSE,
		ANSI_CHARSET,
		OUT_TT_PRECIS,
		CLIP_DEFAULT_PRECIS,
		ANTIALIASED_QUALITY,
		FF_DONTCARE | DEFAULT_PITCH,
		"Algerian"
	);

	oldfont = (HFONT)SelectObject(ghdc, font);
	wglUseFontBitmaps(ghdc, 32, 96, baseMedium);
	GetCharWidth32(ghdc, 32, 127, charWidthMedium);
	GetTextMetrics(ghdc, &tm);
	capHeightMedium = tm.tmAscent - tm.tmInternalLeading;
	SelectObject(ghdc, oldfont);
	DeleteObject(font);

	baseBody = glGenLists(96);
	font = CreateFont(-42,
		0,
		0,
		0,
		FW_BOLD,
		FALSE,
		FALSE,
		FALSE,
		ANSI_CHARSET,
		OUT_TT_PRECIS,
		CLIP_DEFAULT_PRECIS,
		ANTIALIASED_QUALITY,
		FF_DONTCARE | DEFAULT_PITCH,
		"Algerian"
	);

	oldfont = (HFONT)SelectObject(ghdc, font);
	wglUseFontBitmaps(ghdc, 32, 96, baseBody);
	GetCharWidth32(ghdc, 32, 127, charWidthBody);
	GetTextMetrics(ghdc, &tm);
	capHeightBody = tm.tmAscent - tm.tmInternalLeading;
	SelectObject(ghdc, oldfont);
	DeleteObject(font);
}

GLvoid KillFont(GLvoid)
{
	glDeleteLists(base, 96);
	glDeleteLists(baseSmall, 96);
	glDeleteLists(baseTiny, 96);
	glDeleteLists(baseMedium, 96);
	glDeleteLists(baseBody, 96);
}

GLvoid glPrint(const char* fmt, ...)                // Custom GL "Print" Routine
{
	char text[256];
	va_list ap;

	if (fmt == NULL)
		return;

	va_start(ap, fmt);
	vsprintf(text, fmt, ap);
	va_end(ap);

	glPushAttrib(GL_LIST_BIT);
	glListBase(base - 32);

	glCallLists(strlen(text), GL_UNSIGNED_BYTE, text);
	glPopAttrib();
}

GLvoid glPrintSmall(const char* fmt, ...)
{
	char text[256];
	va_list ap;

	if (fmt == NULL)
		return;

	va_start(ap, fmt);
	vsprintf(text, fmt, ap);
	va_end(ap);

	glPushAttrib(GL_LIST_BIT);
	glListBase(baseSmall - 32);

	glCallLists(strlen(text), GL_UNSIGNED_BYTE, text);
	glPopAttrib();
}

GLvoid glPrintTiny(const char* fmt, ...)
{
	char text[256];
	va_list ap;

	if (fmt == NULL)
		return;

	va_start(ap, fmt);
	vsprintf(text, fmt, ap);
	va_end(ap);

	glPushAttrib(GL_LIST_BIT);
	glListBase(baseTiny - 32);

	glCallLists(strlen(text), GL_UNSIGNED_BYTE, text);
	glPopAttrib();
}

GLvoid glPrintMedium(const char* fmt, ...)
{
	char text[256];
	va_list ap;

	if (fmt == NULL)
		return;

	va_start(ap, fmt);
	vsprintf(text, fmt, ap);
	va_end(ap);

	glPushAttrib(GL_LIST_BIT);
	glListBase(baseMedium - 32);

	glCallLists(strlen(text), GL_UNSIGNED_BYTE, text);
	glPopAttrib();
}

GLvoid glPrintBody(const char* fmt, ...)
{
	char text[256];
	va_list ap;

	if (fmt == NULL)
		return;

	va_start(ap, fmt);
	vsprintf(text, fmt, ap);
	va_end(ap);

	glPushAttrib(GL_LIST_BIT);
	glListBase(baseBody - 32);

	glCallLists(strlen(text), GL_UNSIGNED_BYTE, text);
	glPopAttrib();
}

int textWidth(const int* widths, const char* text)
{
	int total = 0;

	while (*text)
	{
		total += widths[*text - 32];
		text++;
	}
	return total;
}

float lineStartX(const int* widths, const char* line, const char* before)
{
	return (float)(2 * textWidth(widths, before) - textWidth(widths, line)) / (float)winWidth;
}

void suj_AstromedicompText(void)
{
	glColor3f(1.00f, 0.84f, 0.00f);
	glRasterPos3f(lineStartX(charWidth, "ASTROMEDICOMP", ""), 0.0f - capHeight / (float)winHeight, -1.0f);
	glPrint("ASTROMEDICOMP");
}

void suj_RenderText(void)
{
	glColor3f(1.00f, 0.84f, 0.00f);
	glRasterPos3f(lineStartX(charWidth, "RENDER GROUP", ""), 0.2f - capHeight / (float)winHeight, -1.0f);
	glPrint("RENDER");
}

void suj_GroupText(void)
{
	glColor3f(1.00f, 0.84f, 0.00f);
	glRasterPos3f(lineStartX(charWidth, "RENDER GROUP", "RENDER "), 0.2f - capHeight / (float)winHeight, -1.0f);
	glPrint("GROUP");
}

void suj_PresentsText(void)
{
	glColor3f(1.00f, 0.84f, 0.00f);
	glRasterPos3f(lineStartX(charWidth, "PRESENTS", ""), -0.2f - capHeight / (float)winHeight, -1.0f);
	glPrint("PRESENTS");
}

void suj_BirthdayText(void)
{
	glColor3f(1.00f, 0.84f, 0.00f);
	glRasterPos3f(-0.55f, -0.6f, -1.0f);
	glPrint("BIRTHDAY");
}

void suj_DemoText(void)
{
	glColor3f(1.00f, 0.84f, 0.00f);
	glRasterPos3f(0.15f, -0.6f, -1.0f);
	glPrint("DEMO");
}

void suj_Happy(void)
{
	glColor3f(1.00f, 0.84f, 0.00f);
	glRasterPos3f(lineStartX(charWidthMedium, "HAPPY BIRTHDAY PRASAD", ""), 0.0f - capHeightMedium / (float)winHeight, -1.0f);
	glPrintMedium("HAPPY");
}

void suj_Birthday(void)
{
	glColor3f(1.00f, 0.84f, 0.00f);
	glRasterPos3f(lineStartX(charWidthMedium, "HAPPY BIRTHDAY PRASAD", "HAPPY "), 0.0f - capHeightMedium / (float)winHeight, -1.0f);
	glPrintMedium("BIRTHDAY");
}

void suj_PRASAD(void)
{
	glColor3f(1.00f, 0.84f, 0.00f);
	glRasterPos3f(lineStartX(charWidthMedium, "HAPPY BIRTHDAY PRASAD", "HAPPY BIRTHDAY "), 0.0f - capHeightMedium / (float)winHeight, -1.0f);
	glPrintMedium("PRASAD");
}

//pixels above (+) or below (-) the screen center, converted to the -1..1 raster position
#define PX_Y(p) ((p) * 2.0f / (float)winHeight)

void suj_TechnologiesSlide(void)
{
	int i;

	glColor3f(1.00f, 0.84f, 0.00f);
	glRasterPos3f(lineStartX(charWidthSmall, "TECHNOLOGIES USED", ""), PX_Y(140), -1.0f);
	glPrintSmall("TECHNOLOGIES USED");

	glColor3f(1.0f, 1.0f, 1.0f);
	for (i = 0; i < 3; i++)
	{
		glRasterPos3f(lineStartX(charWidthBody, kTechnologies[i], ""), PX_Y(40 - i * 60), -1.0f);
		glPrintBody("%s", kTechnologies[i]);
	}
}

void suj_TeamSlide(void)
{
	glColor3f(1.00f, 0.84f, 0.00f);
	glRasterPos3f(lineStartX(charWidthSmall, "GROUP LEADER", ""), PX_Y(230), -1.0f);
	glPrintSmall("GROUP LEADER");

	glColor3f(1.0f, 1.0f, 1.0f);
	glRasterPos3f(lineStartX(charWidthBody, "GAURI DHUDANDE", ""), PX_Y(170), -1.0f);
	glPrintBody("GAURI DHUDANDE");

	glColor3f(1.00f, 0.84f, 0.00f);
	glRasterPos3f(lineStartX(charWidthSmall, "GROUP MEMBERS", ""), PX_Y(80), -1.0f);
	glPrintSmall("GROUP MEMBERS");

	glColor3f(1.0f, 1.0f, 1.0f);
	glRasterPos3f(lineStartX(charWidthBody, "HARSHAL WADNE", ""), PX_Y(20), -1.0f);
	glPrintBody("HARSHAL WADNE");
	glRasterPos3f(lineStartX(charWidthBody, "YOGESH GUNJAL", ""), PX_Y(-35), -1.0f);
	glPrintBody("YOGESH GUNJAL");
	glRasterPos3f(lineStartX(charWidthBody, "SAGAR RAUT", ""), PX_Y(-90), -1.0f);
	glPrintBody("SAGAR RAUT");
	glRasterPos3f(lineStartX(charWidthBody, "SRINIVAS JAGAVE", ""), PX_Y(-145), -1.0f);
	glPrintBody("SRINIVAS JAGAVE");
	glRasterPos3f(lineStartX(charWidthBody, "HEMANT BAHIRAT", ""), PX_Y(-200), -1.0f);
	glPrintBody("HEMANT BAHIRAT");
}

void suj_GuidesSlide(void)
{
	glColor3f(1.00f, 0.84f, 0.00f);
	glRasterPos3f(lineStartX(charWidthSmall, "UNDER THE GUIDANCE OF", ""), PX_Y(100), -1.0f);
	glPrintSmall("UNDER THE GUIDANCE OF");

	glColor3f(1.0f, 1.0f, 1.0f);
	glRasterPos3f(lineStartX(charWidthBody, "PRANDNYA GOKALE MAM", ""), PX_Y(20), -1.0f);
	glPrintBody("PRANDNYA GOKALE MAM");
	glRasterPos3f(lineStartX(charWidthBody, "DR. RAMA GOKHALE MAM", ""), PX_Y(-50), -1.0f);
	glPrintBody("DR. RAMA GOKHALE MAM");
}

void suj_IgnitedSlide(void)
{
	glColor3f(1.00f, 0.84f, 0.00f);
	glRasterPos3f(lineStartX(charWidthSmall, "IGNITED BY", ""), PX_Y(60), -1.0f);
	glPrintSmall("IGNITED BY");

	glRasterPos3f(lineStartX(charWidthSmall, "DR. ER . VIJAY D GOKHALE", ""), PX_Y(-20), -1.0f);
	glPrintSmall("DR. ER . VIJAY D GOKHALE");
}

void drawBirthdayBanner(void)
{
	glLoadIdentity();
	glTranslatef(0.0f, 0.0f, -1.31f);

	glColor3f(0.78f, 0.06f, 0.28f);
	glLineWidth(3.0f);
	glBegin(GL_LINE_STRIP);
	glVertex3f(-0.50f, 0.40f, 0.0f);
	glVertex3f(0.60f, 0.40f, 0.0f);
	glEnd();
	glLineWidth(1.0f);

	glLoadIdentity();
	glTranslatef(0.0f, 0.0f, -1.29f);

	glColor3f(0.10f, 0.25f, 0.65f);
	glRasterPos3f(0.05f, 0.40f, 0.0f);
	glBitmap(0, 0, 0, 0, -textWidth(charWidthTiny, "HAPPY BIRTHDAY PRASAD") / 2.0f, -(float)(capHeightTiny + 14), NULL);
	glPrintTiny("HAPPY BIRTHDAY PRASAD");
}

void drawMorningPerson(int which, float x, float y)
{
	float s;

	if (which == 0)
	{
		s = (0.27f * (0.6f - y) / 0.8f) / 1.77f;
		glLoadIdentity();
		glTranslatef(x - 0.14f * s, y + 0.88f * s, -1.3f);
		glScalef(s, s, 1.0f);
		PrasadHappyBirthdayPerson();
	}
	else if (which == 1)
	{
		s = (0.27f * (0.6f - y) / 0.8f) / 1.1f;
		glLoadIdentity();
		glTranslatef(x, y + 0.55f * s, -1.3f);
		glScalef(s, s, 1.0f);
		suj_drawPersonWithFlower();
	}
	else
	{
		s = (0.27f * (0.6f - y) / 0.8f) / 1.47f;
		glLoadIdentity();
		glTranslatef(x - 0.06f * s, y + 1.1f * s, -1.3f);
		glScalef(s, s, 1.0f);
		renderPerson(0.0f, 0.0f, 100.0f);
	}
}

//How to go for openGL from our stub code
//1.) ask OS to give its pixel format to match rendering requirements this will require device context too
// 2.) choose and select thta OS given pixel format to match our rendering requirements
//3.) use bridging API to create rendering context according to chosen pixel format and device context
//4.) make that rendering context as current rendering context for rendering
//5.) start rendering API calls