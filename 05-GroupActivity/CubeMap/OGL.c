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
#define MAX_LIMIT_TRANSLATEX 10.0
#define MIN_LIMIT_TRANSLATEX -10.0
#define MAX_LIMIT_TRANSLATEY 10.0
#define MIN_LIMIT_TRANSLATEY -10.0
#define MAX_LIMIT_TRANSLATEZ 10.0
#define MIN_LIMIT_TRANSLATEZ -10.0
#define increment 1.0f
#define decrement 1.0f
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
GLuint texture_nx = 0;
GLuint texture_ny = 0;
GLuint texture_nz = 0;
GLuint texture_px = 0;
GLuint texture_py = 0;
GLuint texture_pz = 0;
GLfloat translateX = 0.0f;
GLfloat translateY = 0.0f;
GLfloat translateZ = -10.0f;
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
		TEXT("Cubemap : Harshal Wadne"),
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
		case 'D':
		case 'd':
			if (translateX <= MAX_LIMIT_TRANSLATEX)
				translateX += increment;
			break;
		case 'A':
		case 'a':
			if (translateX >= MIN_LIMIT_TRANSLATEX)
				translateX -= decrement;
			break;
		case 'W':
		case 'w':
			if (translateY <= MAX_LIMIT_TRANSLATEY)
				translateY += increment;
			break;
		case 'S':
		case 's':
			if (translateY >= MIN_LIMIT_TRANSLATEY)
				translateY -= decrement;
			break;
		case 'Q':
		case 'q':
			if (translateZ <= MAX_LIMIT_TRANSLATEZ)
				translateZ += increment;
			break;
		case 'E':
		case 'e':
			if (translateZ >= MIN_LIMIT_TRANSLATEZ)
				translateZ -= decrement;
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
	BOOL loadGLTexture(GLuint*, TCHAR[]);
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

	//load Textures 
	BOOL bResult = FALSE;
	bResult = loadGLTexture(&texture_nx, MAKEINTRESOURCE(IDBITMAP_NX)); //(address of texture , name of texture whihc is in our case "IDBITMAP_STONE" and "IDBITMAP_KUNDALI")
	if (bResult == FALSE) {
		fprintf(gpFile, "load Gl texture failed for GL nx texture failed \n");
		return -6;
	}

	bResult = loadGLTexture(&texture_ny, MAKEINTRESOURCE(IDBITMAP_NY)); //(address of texture , name of texture whihc is in our case "IDBITMAP_STONE" and "IDBITMAP_KUNDALI")
	if (bResult == FALSE) {
		fprintf(gpFile, "load Gl texture failed for GL ny texture failed \n");
		return -7;
	}

	bResult = loadGLTexture(&texture_nz, MAKEINTRESOURCE(IDBITMAP_NZ)); //(address of texture , name of texture whihc is in our case "IDBITMAP_STONE" and "IDBITMAP_KUNDALI")
	if (bResult == FALSE) {
		fprintf(gpFile, "load Gl texture failed for GL nz texture failed \n");
		return -8;
	}

	bResult = loadGLTexture(&texture_px, MAKEINTRESOURCE(IDBITMAP_PX)); //(address of texture , name of texture whihc is in our case "IDBITMAP_STONE" and "IDBITMAP_KUNDALI")
	if (bResult == FALSE) {
		fprintf(gpFile, "load Gl texture failed for GL px texture failed \n");
		return -9;
	}

	bResult = loadGLTexture(&texture_py, MAKEINTRESOURCE(IDBITMAP_PY)); //(address of texture , name of texture whihc is in our case "IDBITMAP_STONE" and "IDBITMAP_KUNDALI")
	if (bResult == FALSE) {
		fprintf(gpFile, "load Gl texture failed for GL py texture failed \n");
		return -10;
	}

	bResult = loadGLTexture(&texture_pz, MAKEINTRESOURCE(IDBITMAP_PZ)); //(address of texture , name of texture whihc is in our case "IDBITMAP_STONE" and "IDBITMAP_KUNDALI")
	if (bResult == FALSE) {
		fprintf(gpFile, "load Gl texture failed for GL pz texture failed \n");
		return -11;
	}

	//enable texturing
	glEnable(GL_TEXTURE_2D);

	//steps for load gl texture 
	// - > load the image resource and get its handle
	// - > use this handle to get the windows struct BITMAP object
	// - > decide how opengl should store and align the bits of the image in the memory 
	// - > create the openGL texture object
	// - > Bind with that newly created opengl texture object
	// - > set the texture object's parameters
	// - > accordingly build opengl texture object and its mipmaps
	// - > unbind with the opengl texture object
	// - > delete windows textur object



	//warmup resize call
	resize(WIN_WIDTH, WIN_HEIGHT);


	return 0;
}



BOOL loadGLTexture(GLuint* tex, TCHAR imageResourceID[])
{
	//variable declarations
	HBITMAP hbitmap = NULL;
	BITMAP bmp;

	//code
	hbitmap = (HBITMAP)LoadImage(GetModuleHandle(NULL), imageResourceID, IMAGE_BITMAP, 0, 0, LR_CREATEDIBSECTION);
	// image load kr apan window la sangto , window aplya exe cha handle magto mg apan getmodule handle ni sotta cha exe cha handle deto manhun NULL dilay jr dusri exe asli asti tr techa naav ala asta ,
	// 0,0 manjhge height and width of image if image is of bitmap and it will change for icon and cursor type of image
	//DIB device indepenedet section 
	if (hbitmap == NULL)
	{
		fprintf(gpFile, "loadimage () failed \n");
		return FALSE;
	}

	GetObject(hbitmap, sizeof(bmp), &bmp);

	glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
	glGenTextures(1, tex);
	glBindTexture(GL_TEXTURE_2D, *tex);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR); //texel = texture cha pixel
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	gluBuild2DMipmaps(GL_TEXTURE_2D, 3, bmp.bmWidth, bmp.bmHeight, GL_BGR_EXT, GL_UNSIGNED_BYTE, bmp.bmBits);//this is not in PP
	glBindTexture(GL_TEXTURE_2D, 0);
	DeleteObject(hbitmap);

	return TRUE;

}

void update(void) {
	//code

	anglePyramaid = anglePyramaid + 0.07f;
	if (anglePyramaid >= 360.0f)
		anglePyramaid = anglePyramaid - 360.0f;
	angleCube = angleCube + 0.07f;
	if (angleCube >= 360.0f)
		angleCube = angleCube - 360.0f;
}



void render(void) {
	//code
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	gluLookAt(translateX, translateY, translateZ, 0, 0, 0, 0, 1, 0);
	glBindTexture(GL_TEXTURE_2D, texture_pz);
	// Draw Cube (colored vertices)
	glBegin(GL_QUADS);
	//front face 
	//glColor3f(1.0f, 0.0f, 0.0f);
	glTexCoord2f(1.0f, 1.0f);
	glVertex3f(10.0f, 10.0f, 10.0f);
	glTexCoord2f(0.0, 1.0f);
	glVertex3f(-10.0f, 10.0f, 10.0f);
	glTexCoord2f(0.0f, 0.0f);
	glVertex3f(-10.0f, -10.0f, 10.0f);
	glTexCoord2f(1.0f, 0.0f);
	glVertex3f(10.0f, -10.0f, 10.0f);
	glEnd();
	glBindTexture(GL_TEXTURE_2D, 0);

	glBindTexture(GL_TEXTURE_2D, texture_px);
	glBegin(GL_QUADS);
	//rigth face
	//glColor3f(0.0f, 1.0f, 0.0f);
	glTexCoord2f(1.0f, 1.0f);
	glVertex3f(10.0f, 10.0f, -10.0f);
	glTexCoord2f(0.0f, 1.0f);
	glVertex3f(10.0f, 10.0f, 10.0f);
	glTexCoord2f(0.0f, 0.0f);
	glVertex3f(10.0f, -10.0f, 10.0f);
	glTexCoord2f(1.0f, 0.0f);
	glVertex3f(10.0f, -10.0f, -10.0f);
	glEnd();
	glBindTexture(GL_TEXTURE_2D, 0);

	glBindTexture(GL_TEXTURE_2D, texture_nz);
	glBegin(GL_QUADS);
	//back
	//glColor3f(0.0f, 0.0f, 1.0f);
	glTexCoord2f(1.0f, 1.0f);
	glVertex3f(10.0f, 10.0f, -10.0f);
	glTexCoord2f(0.0f, 1.0f);
	glVertex3f(-10.0f, 10.0f, -10.0f);
	glTexCoord2f(0.0f, 0.0f);
	glVertex3f(-10.0f, -10.0f, -10.0f);
	glTexCoord2f(1.0f, 0.0f);
	glVertex3f(10.0f, -10.0f, -10.0f);
	glEnd();
	glBindTexture(GL_TEXTURE_2D, 0);

	glBindTexture(GL_TEXTURE_2D, texture_nx);
	glBegin(GL_QUADS);
	//Left face
	//glColor3f(0.0f, 1.0f, 1.0f);
	glTexCoord2f(1.0f, 1.0f);
	glVertex3f(-10.0f, 10.0f, 10.0f);
	glTexCoord2f(0.0f, 1.0f);
	glVertex3f(-10.0f, 10.0f, -10.0f);
	glTexCoord2f(0.0f, 0.0f);
	glVertex3f(-10.0f, -10.0f, -10.0f);
	glTexCoord2f(1.0f, 0.0f);
	glVertex3f(-10.0f, -10.0f, 10.0f);
	glEnd();
	glBindTexture(GL_TEXTURE_2D, 0);

	glBindTexture(GL_TEXTURE_2D, texture_py);
	glBegin(GL_QUADS);
	//Top face
	//glColor3f(1.0f, 0.0f, 1.0f);
	glTexCoord2f(1.0f, 1.0f);
	glVertex3f(10.0f, 10.0f, -10.0f);
	glTexCoord2f(0.0f, 1.0f);
	glVertex3f(-10.0f, 10.0f, -10.0f);
	glTexCoord2f(0.0f, 0.0f);
	glVertex3f(-10.0f, 10.0f, 10.0f);
	glTexCoord2f(1.0f, 0.0f);
	glVertex3f(10.0f, 10.0f, 10.0f);
	glEnd();
	glBindTexture(GL_TEXTURE_2D, 0);

	glBindTexture(GL_TEXTURE_2D, texture_ny);
	glBegin(GL_QUADS);
	//Bottom face
	//glColor3f(1.0f, 1.0f, 0.0f);
	glTexCoord2f(1.0f, 1.0f);
	glVertex3f(10.0f, -10.0f, 10.0f);
	glTexCoord2f(0.0f, 1.0f);
	glVertex3f(-10.0f, -10.0f, 10.0f);
	glTexCoord2f(0.0f, 0.0f);
	glVertex3f(-10.0f, -10.0f, -10.0f);
	glTexCoord2f(1.0f, 0.0f);
	glVertex3f(10.0f, -10.0f, -10.0f);
	glEnd();
	glBindTexture(GL_TEXTURE_2D, 0);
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

	//if (texture_kundali == TRUE) {
	//	glDeleteTextures(1, &texture_kundali);
	//	texture_kundali = 0;
	//}

	//if (texture_Stone == TRUE) {
	//	glDeleteTextures(1, &texture_Stone);
	//	texture_Stone = 0;
	//}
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