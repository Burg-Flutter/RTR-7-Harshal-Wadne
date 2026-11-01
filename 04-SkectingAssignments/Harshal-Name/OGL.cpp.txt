#include <GL/freeglut.h>
#include<math.h>
#define har_VALUE_FROM_PERCENT(complete_value, har_percent) (((complete_value) * (har_percent)) / 100.0f)
bool bIsFullScreen = false;
float har_percent = 100.0f;
float har_xPosition = 0.0f;
float har_yPosition = 0.0f;

void initialize(void);
void uninitialize(void);
void resize(int, int);
void display(void);
void keyboard(unsigned char, int, int);
void mouse(int, int, int, int);

int main(int argc, char* argv[])
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);

    glutInitWindowSize(800, 600);
    glutInitWindowPosition(100, 100);

    glutCreateWindow("HARSHAL : Harshal-Wadne");

    initialize();

    glutReshapeFunc(resize);
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutMouseFunc(mouse);
    glutCloseFunc(uninitialize);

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
    // code
    glClear(GL_COLOR_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();


    // H
    glBegin(GL_QUADS);
    glColor3f(1.000f, 0.750f, 0.300f);

    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.93f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.88f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.88f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.93f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.4f, har_percent));

    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.80f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.75f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.75f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.80f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.4f, har_percent));

    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.88f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.03f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.80f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.03f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.80f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.03f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.88f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.03f, har_percent));
    glEnd();

    // A
    glBegin(GL_QUADS);

    glColor3f(0.967f, 0.672f, 0.253f);

    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.65f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.60f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.60f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.65f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.4f, har_percent));

    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.52f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.47f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.47f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.52f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.4f, har_percent));

    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.65f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.47f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.47f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.35f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.65f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.35f, har_percent));

    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.60f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.03f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.52f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.03f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.52f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.03f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.60f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.03f, har_percent));
    glEnd();

    // R
    glBegin(GL_QUADS);

    glColor3f(0.933f, 0.593f, 0.207f);

    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.37f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.32f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.32f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.37f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.4f, har_percent));

    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.37f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.19f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.19f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.35f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.37f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.35f, har_percent));

    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.24f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.35f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.19f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.35f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.19f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.05f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.24f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.05f, har_percent));

    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.37f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.05f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.19f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.05f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.19f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.0f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.37f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.0f, har_percent));

    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.32f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.0f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.27f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.0f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.19f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.24f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.4f, har_percent));
    glEnd();

    // S
    glBegin(GL_QUADS);

    glColor3f(0.900f, 0.515f, 0.160f);

    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.09f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.09f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.09f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.35f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.09f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.35f, har_percent));

    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.09f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.04f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.04f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.0f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.09f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.0f, har_percent));

    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.09f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.03f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.09f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.03f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.09f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.03f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.09f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.03f, har_percent));

    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.04f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.0f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.09f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.0f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.09f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.04f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.4f, har_percent));

    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.09f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.35f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.09f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.35f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.09f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.09f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.4f, har_percent));
    glEnd();

    //H
    glBegin(GL_QUADS);
    glColor3f(0.867f, 0.437f, 0.113f);

    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.19f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.24f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.24f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.19f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.4f, har_percent));

    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.32f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.37f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.37f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.32f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.4f, har_percent));

    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.24f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.03f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.32f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.03f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.32f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.03f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.24f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.03f, har_percent));
    glEnd();

    // A
    glBegin(GL_QUADS);

    glColor3f(0.833f, 0.358f, 0.067f);

    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.47f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.52f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.52f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.47f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.4f, har_percent));

    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.60f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.65f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.65f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.60f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.4f, har_percent));

    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.47f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.65f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.65f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.35f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.47f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.35f, har_percent));

    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.52f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.03f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.60f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.03f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.60f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.03f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.52f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.03f, har_percent));
    glEnd();

    // L
    glBegin(GL_QUADS);

    glColor3f(0.800f, 0.280f, 0.020f);

    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.75f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.80f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.80f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.75f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.4f, har_percent));

    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.75f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.35f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.93f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.35f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.93f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.75f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.4f, har_percent));
    glEnd();

    glutSwapBuffers();


}

void keyboard(unsigned char key, int x, int y)
{
    switch (key)
    {
    case 27:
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