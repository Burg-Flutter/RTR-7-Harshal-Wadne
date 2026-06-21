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
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
}

void resize(int width, int height)
{
    if (height <= 0)
        height = 1;

    glViewport(0, 0, width, height);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
}


void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    //A

    glBegin(GL_QUADS);
    glColor3f(1, 0, 1);

    glVertex2f(-0.99f, 0.6f);
    glVertex2f(-0.96f, 0.6f);
    glVertex2f(-0.96f, 0.2f);
    glVertex2f(-0.99f, 0.2f);

    glVertex2f(-0.99f, 0.6f);
    glVertex2f(-0.87f, 0.6f);
    glVertex2f(-0.87f, 0.55f);
    glVertex2f(-0.99f, 0.55f);

    glVertex2f(-0.87f, 0.6f);
    glVertex2f(-0.90f, 0.6f);
    glVertex2f(-0.90f, 0.2f);
    glVertex2f(-0.87f, 0.2f);

    glVertex2f(-0.99f, 0.42f);
    glVertex2f(-0.87f, 0.42f);
    glVertex2f(-0.87f, 0.38f);
    glVertex2f(-0.99f, 0.38f);

    glEnd();

    // S

    glBegin(GL_QUADS);

    glColor3f(1.0f, 0.5f, 0.0f);

    // Top Horizontal
    glVertex2f(-0.85f, 0.60f);
    glVertex2f(-0.73f, 0.60f);
    glVertex2f(-0.73f, 0.55f);
    glVertex2f(-0.85f, 0.55f);

    // Upper Left Vertical
    glVertex2f(-0.85f, 0.60f);
    glVertex2f(-0.82f, 0.60f);
    glVertex2f(-0.82f, 0.40f);
    glVertex2f(-0.85f, 0.40f);

    // Middle Horizontal
    glVertex2f(-0.85f, 0.425f);
    glVertex2f(-0.73f, 0.425f);
    glVertex2f(-0.73f, 0.375f);
    glVertex2f(-0.85f, 0.375f);

    // Lower Right Vertical
    glVertex2f(-0.76f, 0.40f);
    glVertex2f(-0.73f, 0.40f);
    glVertex2f(-0.73f, 0.20f);
    glVertex2f(-0.76f, 0.20f);

    // Bottom Horizontal
    glVertex2f(-0.85f, 0.25f);
    glVertex2f(-0.73f, 0.25f);
    glVertex2f(-0.73f, 0.20f);
    glVertex2f(-0.85f, 0.20f);

    glEnd();

    // T

    glBegin(GL_QUADS);

    glColor3f(1.0f, 0.5f, 0.0f);

    // Top Horizontal
    glVertex2f(-0.71f, 0.60f);
    glVertex2f(-0.59f, 0.60f);
    glVertex2f(-0.59f, 0.55f);
    glVertex2f(-0.71f, 0.55f);

    // Center Vertical
    glVertex2f(-0.65f, 0.60f);
    glVertex2f(-0.62f, 0.60f);
    glVertex2f(-0.62f, 0.20f);
    glVertex2f(-0.65f, 0.20f);

    glEnd();

    // R

    glBegin(GL_QUADS);

    glColor3f(1.0f, 0.5f, 0.0f);

    // Left Vertical
    glVertex2f(-0.57f, 0.60f);
    glVertex2f(-0.54f, 0.60f);
    glVertex2f(-0.54f, 0.20f);
    glVertex2f(-0.57f, 0.20f);

    // Top Horizontal
    glVertex2f(-0.57f, 0.60f);
    glVertex2f(-0.45f, 0.60f);
    glVertex2f(-0.45f, 0.55f);
    glVertex2f(-0.57f, 0.55f);

    // Middle Horizontal
    glVertex2f(-0.57f, 0.425f);
    glVertex2f(-0.45f, 0.425f);
    glVertex2f(-0.45f, 0.375f);
    glVertex2f(-0.57f, 0.375f);

    // Upper Right Vertical
    glVertex2f(-0.48f, 0.60f);
    glVertex2f(-0.45f, 0.60f);
    glVertex2f(-0.45f, 0.375f);
    glVertex2f(-0.48f, 0.375f);

    // Diagonal Leg (approximated using quads)
    glVertex2f(-0.54f, 0.375f);
    glVertex2f(-0.50f, 0.375f);
    glVertex2f(-0.44f, 0.20f);
    glVertex2f(-0.48f, 0.20f);

    glEnd();

    glBegin(GL_QUADS);

    glColor3f(1.0f, 0.5f, 0.0f);

    // Left
    glVertex2f(-0.43f, 0.60f);
    glVertex2f(-0.40f, 0.60f);
    glVertex2f(-0.40f, 0.20f);
    glVertex2f(-0.43f, 0.20f);

    // Right
    glVertex2f(-0.31f, 0.60f);
    glVertex2f(-0.28f, 0.60f);
    glVertex2f(-0.28f, 0.20f);
    glVertex2f(-0.31f, 0.20f);

    // Top
    glVertex2f(-0.43f, 0.60f);
    glVertex2f(-0.28f, 0.60f);
    glVertex2f(-0.28f, 0.55f);
    glVertex2f(-0.43f, 0.55f);

    // Bottom
    glVertex2f(-0.43f, 0.25f);
    glVertex2f(-0.28f, 0.25f);
    glVertex2f(-0.28f, 0.20f);
    glVertex2f(-0.43f, 0.20f);

    glEnd();

    // M

    glBegin(GL_QUADS);

    // Left Vertical
    glVertex2f(-0.26f, 0.60f);
    glVertex2f(-0.23f, 0.60f);
    glVertex2f(-0.23f, 0.20f);
    glVertex2f(-0.26f, 0.20f);

    // Diagonal
    glVertex2f(-0.23f, 0.60f);
    glVertex2f(-0.18f, 0.58f);
    glVertex2f(-0.15f, 0.40f);
    glVertex2f(-0.20f, 0.40f);

    // Center Vertical
    glVertex2f(-0.15f, 0.60f);
    glVertex2f(-0.12f, 0.60f);
    glVertex2f(-0.12f, 0.40f);
    glVertex2f(-0.15f, 0.40f);

    // Right Vertical
    glVertex2f(-0.03f, 0.60f);
    glVertex2f(0.00f, 0.60f);
    glVertex2f(0.00f, 0.20f);
    glVertex2f(-0.03f, 0.20f);

    glEnd();

    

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