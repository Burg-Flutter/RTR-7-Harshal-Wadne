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
    if (height == 0)
        height = 1;

    glViewport(0, 0, width, height);

    glMatrixMode(GL_PROJECTION);

    glLoadIdentity();

    float aspect =  //itha apan adi aspect ratio kadla screen cha
        (float)width / (float)height;

    if (width >= height) //ata apli screen chi width jast ahe so apan current screen cha aspect 800/600 = 1.33 , so apan aplya screen che coordinates chi range 1.0 cha jagi 1.33 set keli
    {
        gluOrtho2D(
            -aspect,
            aspect,
            -1,
            1
        );
    }
    else
    {
        gluOrtho2D(
            -1,
            1,
            -1 / aspect,
            1 / aspect
        );
    }
}

void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    //Square

    glBegin(GL_QUADS);

    glColor3f(1, 0, 1);

    glVertex2f(-1.0f, 0.6f);
    glVertex2f(-0.6f, 0.6f);
    glVertex2f(-0.6f, 0.2f);
    glVertex2f(-1.0f, 0.2f);

    glEnd();

    //Rectangle

    glBegin(GL_QUADS);
    glColor3f(0, 0, 1);

    glVertex2f(-0.4f, 0.6f);
    glVertex2f(-0.2f, 0.6f);
    glVertex2f(-0.2f, 0.2f);
    glVertex2f(-0.4f, 0.2f);
    glEnd();

    //Home=====
    //upper-top 



    glBegin(GL_TRIANGLES);
    glColor3f(1, 0, 0);

    glVertex2f(0.4f, 0.6f);
    glVertex2f(0.6f, 0.8f);
    glVertex2f(0.8f, 0.6f);
    glEnd();


    //Lower body

    glBegin(GL_QUADS);
    glColor3f(1, 0, 0);
    glVertex2f(0.4f, 0.6f);
    glVertex2f(0.8f, 0.6f);
    glVertex2f(0.8f, 0.2f);
    glVertex2f(0.4f, 0.2f);
    glEnd();

    //Circle
    glBegin(GL_POLYGON);
    glColor3f(1.0f, 0.81f, 0.157f);

    for (int angle = 0;
        angle < 360;
        angle++)
    {
        float rad =
            angle * 3.14 / 180;

        float x =
            0.3 * cos(rad);

        float y =
            0.3 * sin(rad);

        glVertex2f(x, y);
    }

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