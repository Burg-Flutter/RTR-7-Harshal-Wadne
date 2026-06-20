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

    glutCreateWindow("Scenery : Harshal-Wadne");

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
void drawMountain(
    float x,
    float y,
    float width,
    float height)
{
    glBegin(GL_TRIANGLES);

    glVertex2f(
        x,
        y
    );

    glVertex2f(
        x + (width / 2),
        y + height
    );

    glVertex2f(
        x + width,
        y 
    );

    glEnd();
}

void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // SKY

    glBegin(GL_QUADS);
    glColor3f(0.00f, 0.35f, 0.70f);
    glVertex2f(-1.33f, 1.33f);
    glColor3f(0.00f, 0.35f, 0.70f);
    glVertex2f(1.33f, 1.33f);
    glColor3f(0.25f, 0.85f, 1.0f);
    glVertex2f(1.33f, 0.5f);
    glColor3f(0.25f, 0.85f, 1.0f);
    glVertex2f(-1.33f, 0.5f);
    glEnd();

    // GROUND

    glBegin(GL_QUADS);

    glColor3f(0.85f, 0.70f, 0.50f);
    glVertex2f(-1.33f, 0.5f);
    glColor3f(0.85f, 0.70f, 0.50f);
    glVertex2f(1.33f, 0.5f);
    glColor3f(0.45f, 0.28f, 0.12f);
    glVertex2f(1.33f, -1.33f);
    glColor3f(0.45f, 0.28f, 0.12f);
    glVertex2f(-1.33f, -1.33f);
    glEnd();
    // LEFT MOUNTAINS

    drawMountain(-1.0f, 0.5f, 0.2f, 0.2f);
    drawMountain(-0.9f, 0.5f, 0.3f, 0.4f);
    drawMountain(-0.6f, 0.5f, 0.2f, 0.2f);
    drawMountain(-0.4f, 0.5f, 0.4f, 0.5f);



    // SUN

    glBegin(GL_POLYGON);

    for (int angle = 0;angle < 360;angle++)
    {
        float rad =angle * 3.14f / 180;

        float x = 0.12f * cos(rad);
        float y =
            0.12f * sin(rad);

        if (angle < 180)
            glColor3f(1.0f,1.0f,0.2f);
        else
            glColor3f(1.0f,0.65f,0.0f);

        glVertex2f(x + 0.25f,y + 0.75f);
    }

    glEnd();



    // RIGHT MOUNTAINS

    drawMountain(0.0f, 0.5f, 0.2f, 0.2f);
    drawMountain(0.2f, 0.5f, 0.3f, 0.4f);
    drawMountain(0.5f, 0.5f, 0.2f, 0.2f);
    drawMountain(0.6f, 0.5f, 0.3f, 0.4f);



    // TEMPLE ROOF

    glColor3f(0.761f,0.298f,0.224f);
    drawMountain(0.2f,-0.4f,0.4f,0.3f);



    // TEMPLE BODY
    glBegin(GL_QUADS);
    glColor3f(1.0f, 0.50f, 0.25f);
    glVertex2f(0.2f, -0.4f);
    glColor3f(0.90f, 0.40f, 0.20f);
    glVertex2f(0.6f, -0.4f);
    glColor3f(0.70f, 0.20f, 0.10f);
    glVertex2f(0.6f, -1.33f);
    glColor3f(0.75f, 0.25f, 0.12f);
    glVertex2f(0.2f, -1.33f);
    glEnd();

    // DOOR

    glBegin(GL_QUADS);
    glColor3f(0.95f, 0.95f, 0.95f);
    glVertex2f(0.3f, -0.55f);
    glVertex2f(0.5f, -0.55f);
    glVertex2f(0.5f, -1.33f);
    glVertex2f(0.3f, -1.33f);
    glEnd();
    // FLAG STICK

    glBegin(GL_QUADS);
    glColor3f(0.40f, 0.20f, 0.05f);
    glVertex2f(0.39f, -0.1f);
    glVertex2f(0.41f, -0.1f);
    glVertex2f(0.41f, 0.2f);
    glVertex2f(0.39f, 0.2f);
    glEnd();



    // FLAG

    glBegin(GL_TRIANGLES);
    glColor3f(1, 0.2f, 0.2f);
    glVertex2f(0.41f, 0.2f);
    glColor3f(0.7f, 0, 0);
    glVertex2f(0.55f, 0.15f);
    glColor3f(1, 0, 0);
    glVertex2f(0.41f, 0.10f);
    glEnd();



    // TREE

    glColor3f( 0.10f,0.95f,0.10f);
    drawMountain(-0.7f,-0.4f,0.4f,0.3f);
    drawMountain(-0.7f, -0.7f,0.4f,0.3f);



    // TREE TRUNK

    glBegin(GL_QUADS);

    glColor3f(0.45f, 0.15f, 0.10f);

    glVertex2f(-0.55f, -0.7f);

    glVertex2f(-0.45f, -0.7f);

    glColor3f(0.25f, 0.08f, 0.04f);

    glVertex2f(-0.45f, -1.0f);

    glVertex2f(-0.55f, -1.0f);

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