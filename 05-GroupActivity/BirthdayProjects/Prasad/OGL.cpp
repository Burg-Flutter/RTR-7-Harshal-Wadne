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
void drawGroundBushes(void);
void drawTreeTrunk(void);
void drawTreeCanopy(void);

// Helper functions for geometry
void drawPolyTriangle(float x1, float y1, float x2, float y2, float x3, float y3, float r, float g, float b);
void drawLowPolyPolygon(float cx, float cy, float radius, int sides, float r, float g, float b);

int main(int argc, char* argv[])
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowSize(800, 600);
    glutInitWindowPosition(100, 100);

    glutCreateWindow("HARSHAL : Geometric Autumn Tree");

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
    // White background to make the tree colors pop
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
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

    // Draw from back to front
    drawGroundBushes();
    drawTreeTrunk();
    drawTreeCanopy();

    glutSwapBuffers();
}

// ----------------------------------------------------
// SCENE FUNCTIONS
// ----------------------------------------------------

void drawGroundBushes(void)
{
    // A collection of overlapping triangles to simulate the low-poly grassy mound

    // Bottom base layer
    drawPolyTriangle(-0.9f, -0.9f, 0.0f, -0.7f, -0.5f, -0.6f, 0.30f, 0.50f, 0.20f);
    drawPolyTriangle(0.0f, -0.7f, 0.9f, -0.9f, 0.5f, -0.6f, 0.25f, 0.45f, 0.15f);

    // Mid layer
    drawPolyTriangle(-0.6f, -0.8f, -0.2f, -0.5f, 0.0f, -0.7f, 0.35f, 0.55f, 0.25f);
    drawPolyTriangle(0.0f, -0.7f, 0.2f, -0.5f, 0.6f, -0.8f, 0.20f, 0.40f, 0.15f);

    // Front highlights (bushes near the trunk)
    drawPolyTriangle(-0.3f, -0.7f, -0.1f, -0.4f, 0.1f, -0.7f, 0.40f, 0.60f, 0.30f);
    drawPolyTriangle(-0.1f, -0.7f, 0.1f, -0.4f, 0.3f, -0.7f, 0.30f, 0.50f, 0.20f);
    drawPolyTriangle(-0.2f, -0.6f, 0.0f, -0.45f, 0.2f, -0.6f, 0.45f, 0.65f, 0.35f);
}

void drawTreeTrunk(void)
{
    // Main Trunk
    glColor3f(0.35f, 0.20f, 0.10f); // Dark Brown
    glBegin(GL_QUADS);
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.15f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.7f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.15f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.7f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.05f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.0f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.05f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.0f, har_percent));
    glEnd();

    // Left Main Branch
    glBegin(GL_QUADS);
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.05f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.1f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.0f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.1f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.3f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.3f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.4f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.2f, har_percent));
    glEnd();

    // Right Main Branch
    glBegin(GL_QUADS);
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.0f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.1f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.05f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.1f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.4f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.2f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.3f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.3f, har_percent));
    glEnd();

    // Center Small Branch
    glBegin(GL_TRIANGLES);
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.04f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.0f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.04f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.0f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.0f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.4f, har_percent));
    glEnd();
}

void drawTreeCanopy(void)
{
    // LEFT SIDE (Summer Green Leaves)
    drawLowPolyPolygon(-0.35f, 0.35f, 0.25f, 8, 0.15f, 0.40f, 0.20f); // Dark green
    drawLowPolyPolygon(-0.15f, 0.45f, 0.20f, 7, 0.20f, 0.45f, 0.25f);
    drawLowPolyPolygon(-0.45f, 0.15f, 0.18f, 6, 0.10f, 0.35f, 0.15f);
    drawLowPolyPolygon(-0.55f, 0.25f, 0.15f, 7, 0.25f, 0.50f, 0.30f); // Light green highlight
    drawLowPolyPolygon(-0.25f, 0.55f, 0.18f, 8, 0.18f, 0.42f, 0.22f);

    // RIGHT SIDE (Autumn Orange/Yellow Leaves)
    drawLowPolyPolygon(0.35f, 0.35f, 0.25f, 8, 0.85f, 0.45f, 0.10f); // Orange
    drawLowPolyPolygon(0.15f, 0.45f, 0.20f, 7, 0.90f, 0.60f, 0.15f); // Yellow-Orange
    drawLowPolyPolygon(0.45f, 0.15f, 0.18f, 6, 0.80f, 0.35f, 0.10f); // Dark Orange
    drawLowPolyPolygon(0.55f, 0.25f, 0.15f, 7, 0.95f, 0.75f, 0.20f); // Bright Yellow highlight
    drawLowPolyPolygon(0.25f, 0.55f, 0.18f, 8, 0.90f, 0.50f, 0.12f);

    // CENTER (Blending the two sides at the top)
    drawLowPolyPolygon(-0.08f, 0.60f, 0.18f, 7, 0.20f, 0.45f, 0.25f); // Green merging center
    drawLowPolyPolygon(0.08f, 0.60f, 0.18f, 7, 0.90f, 0.60f, 0.15f);  // Orange merging center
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

// Modified to draw low-poly shapes (hexagons, octagons) instead of smooth circles
void drawLowPolyPolygon(float cx, float cy, float radius, int sides, float r, float g, float b)
{
    glColor3f(r, g, b);
    glBegin(GL_POLYGON);

    float scaled_radius = har_VALUE_FROM_PERCENT(radius, har_percent);
    float angle_step = 360.0f / sides;

    for (int i = 0; i < sides; i++)
    {
        float theta = i * angle_step * 3.14159f / 180.0f;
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