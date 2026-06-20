#include <GL/freeglut.h>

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

    glutCreateWindow("My First OpenGL Triangle : Harshal-Wadne");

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
    // Black background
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
    
    //sky
    glBegin(GL_QUADS);
    glColor3f(0.369f, 0.922f, 0.918f);
    glVertex3f(-1.0f, 1.0f, 0.0f);

    glColor3f(0.369f, 0.922f, 0.918f);
    glVertex3f(1.0f, 1.0f, 0.0f);

    glColor3f(0.369f, 0.922f, 0.918f);
    glVertex3f(1.0f, -1.0f, 0.0f);

    glColor3f(0.369f, 0.922f, 0.918f);
    glVertex3f(-1.0f, -1.0f, 0.0f);

    glEnd();

    //main rocket(head)

    glBegin(GL_TRIANGLES);
    glColor3f(0.922f, 0.455f, 0.2f);
    glVertex3f(0.0f, 0.4f, 0.0f);

    glColor3f(0.922f, 0.455f, 0.2f);
    glVertex3f(0.15f, 0.2f, 0.0f);

    glColor3f(0.922f, 0.455f, 0.2f);
    glVertex3f(-0.15f, 0.2f, 0.0f);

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