#include <GL/freeglut.h>
#include <math.h>

// ----------------------------------------------------
// SCALING & TRANSLATION PREFIX
// ----------------------------------------------------
#define har_VALUE_FROM_PERCENT(complete_value, har_percent) (((complete_value) * (har_percent)) / 100.0f)

bool bIsFullScreen = false;
float har_percent = 100.0f;
float har_xPosition = 0.0f;
float har_yPosition = 0.0f;

// Function declarations
void initialize(void);
void uninitialize(void);
void resize(int, int);
void display(void);
void keyboard(unsigned char, int, int);
void mouse(int, int, int, int);

// Scene component functions
void drawSky(void);
void drawWater(void);
void drawStars(void);
void drawMoon(void);
void drawMountains(void);

// Helper functions for geometry
void drawPolyTriangle(float x1, float y1, float x2, float y2, float x3, float y3, float r, float g, float b);
void drawCircle(float cx, float cy, float radius, float r, float g, float b);

int main(int argc, char* argv[])
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowSize(800, 600);
    glutInitWindowPosition(100, 100);

    glutCreateWindow("HARSHAL : Night Scene");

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
    if (height <= 0) height = 1;
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
}

void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    drawSky();
    drawWater();
    drawStars();
    drawMoon();
    drawMountains();

    glutSwapBuffers();
}

// ----------------------------------------------------
// SCENE FUNCTIONS
// ----------------------------------------------------

void drawSky(void)
{
    glBegin(GL_QUADS);
    // Top vertices (Dark Navy Blue)
    glColor3f(0.05f, 0.10f, 0.25f);
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-1.0f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(1.0f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(1.0f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(1.0f, har_percent));

    // Bottom vertices (Lighter Blue-Grey near the mountains)
    glColor3f(0.20f, 0.35f, 0.45f);
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(1.0f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.2f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-1.0f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.2f, har_percent));
    glEnd();
}

void drawWater(void)
{
    glBegin(GL_QUADS);
    // Top of water (lighter, reflecting the horizon)
    glColor3f(0.15f, 0.30f, 0.40f);
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-1.0f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.2f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(1.0f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.2f, har_percent));

    // Bottom of water (darker)
    glColor3f(0.05f, 0.15f, 0.25f);
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(1.0f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-1.0f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-1.0f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-1.0f, har_percent));
    glEnd();
}

void drawStars(void)
{
    drawPolyTriangle(-0.80f, 0.85f, -0.78f, 0.82f, -0.76f, 0.85f, 1.0f, 1.0f, 1.0f);
    drawPolyTriangle(-0.20f, 0.90f, -0.18f, 0.88f, -0.16f, 0.90f, 1.0f, 1.0f, 1.0f);
    drawPolyTriangle(0.40f, 0.75f, 0.42f, 0.72f, 0.44f, 0.75f, 1.0f, 1.0f, 1.0f);
    drawPolyTriangle(0.75f, 0.88f, 0.77f, 0.85f, 0.79f, 0.88f, 1.0f, 1.0f, 1.0f);

    glPointSize(2.0f);
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_POINTS);
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.5f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.6f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.1f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.8f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.6f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.65f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.9f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.7f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.85f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.5f, har_percent));
    glEnd();
}

void drawMoon(void)
{
    // Moon base
    drawCircle(-0.6f, 0.7f, 0.12f, 0.85f, 0.88f, 0.90f);
    // Moon cutout (crescent effect)
    drawCircle(-0.55f, 0.72f, 0.11f, 0.05f, 0.10f, 0.25f);
}

void drawMountains(void)
{
    // 1. Left Mountain (Background)
    drawPolyTriangle(-1.0f, -0.2f, -0.5f, 0.4f, -0.4f, -0.2f, 0.20f, 0.35f, 0.50f); // Light face
    drawPolyTriangle(-0.4f, -0.2f, -0.5f, 0.4f, 0.1f, -0.2f, 0.12f, 0.22f, 0.35f); // Dark face

    // 2. Right Mountain (Background)
    drawPolyTriangle(-0.1f, -0.2f, 0.5f, 0.45f, 0.6f, -0.2f, 0.20f, 0.35f, 0.50f); // Light face
    drawPolyTriangle(0.6f, -0.2f, 0.5f, 0.45f, 1.0f, -0.2f, 0.12f, 0.22f, 0.35f); // Dark face

    // 3. Center Mountain (Foreground - Large, simple peak)
    drawPolyTriangle(-0.7f, -0.2f, 0.0f, 0.7f, 0.1f, -0.2f, 0.30f, 0.50f, 0.65f); // Light face
    drawPolyTriangle(0.1f, -0.2f, 0.0f, 0.7f, 0.8f, -0.2f, 0.15f, 0.30f, 0.45f); // Dark face
}

// ----------------------------------------------------
// HELPER FUNCTIONS
// ----------------------------------------------------

void drawPolyTriangle(float x1, float y1, float x2, float y2, float x3, float y3, float r, float g, float b)
{
    glColor3f(r, g, b);
    glBegin(GL_TRIANGLES);
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(x1, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(y1, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(x2, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(y2, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(x3, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(y3, har_percent));
    glEnd();
}

void drawCircle(float cx, float cy, float radius, float r, float g, float b)
{
    glColor3f(r, g, b);
    glBegin(GL_POLYGON);

    for (int i = 0; i < 360; i++)
    {
        float theta = i * 3.14159f / 180.0f;
        float x = cx + radius * cos(theta);
        float y = cy + radius * sin(theta);

        glVertex2f(
            har_xPosition + har_VALUE_FROM_PERCENT(x, har_percent),
            har_yPosition + har_VALUE_FROM_PERCENT(y, har_percent)
        );
    }
    glEnd();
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
        if (!bIsFullScreen) {
            glutFullScreen();
            bIsFullScreen = true;
        }
        else {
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
    if (button == GLUT_RIGHT_BUTTON) glutLeaveMainLoop();
}

void uninitialize(void) {}