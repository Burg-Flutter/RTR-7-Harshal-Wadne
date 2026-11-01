//Header Files
#include <stdio.h> //for file I/O
#include <windows.h>
#include <stdlib.h>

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
FLOAT anglePyramaid = 0.0f;
FLOAT angleCube = 0.0f;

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
	glEnable(GL_DEPTH_TEST); //sagle depth 1 rahune karan depth vegrya asu shaktat so tya sati ha call 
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
	
	anglePyramaid = anglePyramaid + 0.07f;
	if (anglePyramaid >= 360.0f)
		anglePyramaid = anglePyramaid+360.0f;
	angleCube = angleCube + 0.07f;
	if (angleCube >= 360.0f)
		angleCube = angleCube + 360.0f;
}

void render(void) {
	//code
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	//Trinagle

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	glTranslatef(-1.5f, 0.0f, -5.0f);
	glRotatef(anglePyramaid, 0.0f, 1.0f, 0.0f);
	// Draw Pyramaid (colored vertices)
	glBegin(GL_TRIANGLES);
	//front face

		glColor3f(1.0f, 0.0f, 0.0f);
		glVertex3f(0.0f, 1.0f, 0.0f);
		glColor3f(0.0f, 1.0f, 0.0f);
		glVertex3f(-1.0f, -1.0f, 1.0f);
		glColor3f(0.0f, 0.0f, 1.0f);
		glVertex3f(1.0f, -1.0f, 1.0f);
	//Right face

		glColor3f(1.0f, 0.0f, 0.0f);
		glVertex3f(0.0f, 1.0f, 0.0f);
		glColor3f(0.0f, 0.0f, 1.0f);
		glVertex3f(1.0f, -1.0f, 1.0f);
		glColor3f(0.0f, 1.0f, 0.0f);
		glVertex3f(1.0f, -1.0f, -1.0f);

	//Back face
		glColor3f(1.0f, 0.0f, 1.0f);
		glVertex3f(0.0f, 1.0f, 0.0f);
		glColor3f(0.0f, 1.0f, 0.0f);
		glVertex3f(1.0f, -1.0f, -1.0f);
		glColor3f(0.0f, 0.0f, 1.0f);
		glVertex3f(-1.0f, -1.0f, -1.0f);

	//Left Position
		glColor3f(1.0f, 0.0f, 0.0f);
		glVertex3f(0.0f, 1.0f, 0.0f);
		glColor3f(0.0f, 0.0f, 1.0f);
		glVertex3f(-1.0f, -1.0f, -1.0f);
		glColor3f(0.0f, 1.0f, 0.0f);
		glVertex3f(-1.0f, -1.0f, 1.0f);

	glEnd();
	//Rectangle
	
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	glTranslatef(1.5f, 0.0f, -5.0f);
	glScalef(0.75f, 0.75f, 0.75f);
	//glRotatef(angleCube, 1.0f, 1.0f, 1.0f);
	glRotatef(angleCube, 1.0f, 0.0f, 0.0f);
	glRotatef(angleCube, 0.0f, 1.0f, 0.0f);
	glRotatef(angleCube, 0.0f, 0.0f, 1.0f);
	
	// Draw Cube (colored vertices)
	glBegin(GL_QUADS);
	//front face 
	glColor3f(1.0f, 0.0f, 0.0f);
	glVertex3f(1.0f, 1.0f, 1.0f);
	glVertex3f(-1.0f, 1.0f, 1.0f);
	glVertex3f(-1.0f, -1.0f, 1.0f);
	glVertex3f(1.0f, -1.0f, 1.0f);

	//rigth face
	glColor3f(0.0f, 1.0f, 0.0f);
	glVertex3f(1.0f, 1.0f, -1.0f);
	glVertex3f(1.0f, 1.0f, 1.0f);
	glVertex3f(1.0f, -1.0f, 1.0f);
	glVertex3f(1.0f, -1.0f, -1.0f);
	//back
	glColor3f(0.0f, 0.0f, 1.0f);

	glVertex3f(1.0f, 1.0f, -1.0f);
	glVertex3f(-1.0f, 1.0f, -1.0f);
	glVertex3f(-1.0f, -1.0f, -1.0f);
	glVertex3f(1.0f, -1.0f, -1.0f);

	//Left face
	glColor3f(0.0f, 1.0f, 1.0f);

	glVertex3f(-1.0f, 1.0f, 1.0f);
	glVertex3f(-1.0f, 1.0f, -1.0f);
	glVertex3f(-1.0f, -1.0f, -1.0f);
	glVertex3f(-1.0f, -1.0f, 1.0f);

	//Top face
	glColor3f(1.0f, 0.0f, 1.0f);

	glVertex3f(1.0f, 1.0f, -1.0f);
	glVertex3f(-1.0f, 1.0f, -1.0f);
	glVertex3f(-1.0f, 1.0f, 1.0f);
	glVertex3f(1.0f, 1.0f, 1.0f);

	//Bottom face
	glColor3f(1.0f, 1.0f, 0.0f);

	glVertex3f(1.0f, -1.0f, 1.0f);
	glVertex3f(-1.0f, -1.0f, 1.0f);
	glVertex3f(-1.0f, -1.0f, -1.0f);
	glVertex3f(1.0f, -1.0f, -1.0f);
	glEnd();

	//do double buffering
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