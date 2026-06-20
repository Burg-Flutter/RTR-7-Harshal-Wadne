#include <GL/freeglut.h>
#include<math.h>
bool bIsFullScreen = false;

// Function declarations
void initialize(void);
void uninitialize(void);
void resize(int, int);
void display(void);
void keyboard(unsigned char, int, int);
void mouse(int, int, int, int);

int main(int argc, char* argv[])
{
    // Initialize GLUT
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);

    glutInitWindowSize(800, 600);
    glutInitWindowPosition(100, 100);

    glutCreateWindow("Smilies By Harshal : Harshal-Wadne");

    initialize();

    // Register callback functions
    glutReshapeFunc(resize);
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutMouseFunc(mouse);
    glutCloseFunc(uninitialize);

    // Start event loop
    glutMainLoop();

    return 0;
}

void initialize(void)
{
    glClearColor(1.0f, 0.82f, 1.0f, 1.0f);
}

void resize(int width, int height)
{
    if (height <= 0)
        height = 1;

    glViewport(0, 0, width, height);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    float aspect = (float)width / (float)height;

    glOrtho(
        -aspect,
        aspect,
        -1.0,
        1.0,
        -1.0,
        1.0
    );
}
const float PI = 3.14159265f;

void circle(float radius, float red, float green, float blue, float x_position, float y_position) {
    glColor3f(red, green, blue);
    glBegin(GL_POLYGON);

    for (int angle = 0; angle < 360; angle++)
    {
        float rad =
            angle * PI / 180.0f;

        float x =
            radius * cos(rad);

        float y =
            radius * sin(rad);

        glVertex2f(x + x_position, y + y_position);
    }

    glEnd();
}

void drawEye(float centerX, float centerY) {

    //pandra part
    circle(0.07f, 1, 1, 1, centerX, centerY);

    //bahercha dora

    circle(0.05f, 0, 0, 0, centerX, centerY);

    // aatla dora

    circle(0.02f, 1, 1, 1, centerX, centerY + 0.04f);
}

void smile_mouth(float centerX, float centerY, float halfWidth, float curveDepth)
{
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(3.0f);

    const int SEGMENTS = 12;
    glBegin(GL_LINE_STRIP);
    for (int i = 0; i <= SEGMENTS; i++)
    {
        float t = (float)i / (float)SEGMENTS;                 
        float x = (centerX - halfWidth) + (2.0f * halfWidth * t);

        float y = centerY - (sinf(t * PI) * curveDepth);

        glVertex2f(x, y);
    }
    glEnd();
}

void eyebrow(float centerX, float centerY, float halfWidth, float tiltUp, bool isLeftEye)
{
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(3.0f);

    float outerX = isLeftEye ? (centerX - halfWidth) : (centerX + halfWidth);
    float innerX = isLeftEye ? (centerX + halfWidth) : (centerX - halfWidth);
    float outerTilt = isLeftEye ? tiltUp : tiltUp;

    glBegin(GL_LINES);
    glVertex2f(innerX, centerY);
    glVertex2f(outerX, centerY + outerTilt);
    glEnd();
}

void surprised_mouth(float centerX, float centerY, float radius)
{
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(3.0f);

    glBegin(GL_LINE_STRIP);
    for (int angle = 0; angle <= 360; angle += 20)
    {
        float rad = angle * PI / 180.0f;
        float x = radius * cosf(rad);
        float y = radius * sinf(rad);
        glVertex2f(centerX + x, centerY + y);
    }
    glEnd();
}

void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    //First Smile  

    circle(0.32f, 1.0f, 1.0f, 1.0f, -1.0f, 0.45f);
    circle(0.3f, 0.643f, 0.729f, 0.0f, -1.0f, 0.45f);
    drawEye(-1.0f - 0.1f, 0.45f + 0.1f);
    drawEye(-1.0f - 0.1f, 0.45f + 0.1f);
    drawEye(-1.0f + 0.1f, 0.45f + 0.1f);
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(3.0f);
    glBegin(GL_LINES);
    glVertex2f(-1.0f - 0.08f, 0.45f - 0.10f);
    glVertex2f(-1.0f + 0.08f, 0.45f - 0.10f);
    glEnd();

    //Second Smile 

    circle(0.32f, 1.0f, 1.0f, 1.0f, -0.6f, -0.45f);
    circle(0.3f, 0.420f, 0.557f, 0.137f, -0.6f, -0.45f);
    drawEye(-0.6f - 0.1f, -0.45f + 0.1f);
    drawEye(-0.6f + 0.1f, -0.45f + 0.1f);
    smile_mouth(-0.6f, -0.45f - 0.10f, 0.08f, 0.0f);  

    //Third Smile

    circle(0.32f, 1.0f, 1.0f, 1.0f, -0.2f, 0.45f);
    circle(0.3f, 1.0f, 0.753f, 0.796f, -0.2f, 0.45f);
    drawEye(-0.2f - 0.1f, 0.45f + 0.1f);
    drawEye(-0.2f + 0.1f, 0.45f + 0.1f);
    smile_mouth(-0.2f, 0.45f - 0.06f, 0.10f, 0.07f);   

    //Fourth Smile 

    circle(0.32f, 1.0f, 1.0f, 1.0f, 0.2f, -0.45f);
    circle(0.3f, 0.694f, 0.612f, 0.851f, 0.2f, -0.45f);
    drawEye(0.2f - 0.1f, -0.45f + 0.1f);
    drawEye(0.2f + 0.1f, -0.45f + 0.1f);
    eyebrow(0.2f - 0.1f, -0.45f + 0.19f, 0.06f, -0.04f, true);   
    eyebrow(0.2f + 0.1f, -0.45f + 0.19f, 0.06f, -0.04f, false); 
    smile_mouth(0.2f, -0.45f - 0.12f, 0.09f, -0.06f); 

    //Fifth Smile

    circle(0.32f, 1.0f, 1.0f, 1.0f, 0.6f, 0.45f);
    circle(0.3f, 0.0f, 0.659f, 0.522f, 0.6f, 0.45f);
    drawEye(0.6f - 0.1f, 0.45f + 0.1f);
    drawEye(0.6f + 0.1f, 0.45f + 0.1f);
    eyebrow(0.6f - 0.1f, 0.45f + 0.19f, 0.06f, 0.04f, true);    
    eyebrow(0.6f + 0.1f, 0.45f + 0.19f, 0.06f, 0.04f, false);  
    surprised_mouth(0.6f, 0.45f - 0.10f, 0.045f);   

    //Sixth Smile

    circle(0.32f, 1.0f, 1.0f, 1.0f, 1.0f, -0.45f);
    circle(0.3f, 1.0f, 0.851f, 0.4f, 1.0f, -0.45f);
    drawEye(1.0f - 0.1f, -0.45f + 0.07f);
    drawEye(1.0f + 0.1f, -0.45f + 0.07f);
    smile_mouth(1.0f, -0.45f - 0.08f, 0.09f, 0.06f); 

    glutSwapBuffers();
}

void keyboard(unsigned char key, int x, int y)
{
    switch (key)
    {
    case 27: // ESC key
        glutLeaveMainLoop();
        break;

    case 'F':
    case 'f':
        if (!bIsFullScreen)
        {
            glutFullScreen();
            bIsFullScreen = true;
        }
        else
        {
            glutLeaveFullScreen();
            bIsFullScreen = false;
        }
        break;

    default:
        break;
    }
}

void mouse(int button, int state, int x, int y)
{
    switch (button)
    {
    case GLUT_RIGHT_BUTTON:
        glutLeaveMainLoop();
        break;

    default:
        break;
    }
}

void uninitialize(void)
{
    // Cleanup if needed
}