#include <GL/freeglut.h>
#include <math.h>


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
void drawRoad(void);
void drawMilestones(void);
void drawMilestone(float cx, float cy);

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
    glClearColor(0.2f, 0.8f, 0.2f, 1.0f);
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

    // Call the separated drawing functions
    drawRoad();
    drawMilestones();

    glutSwapBuffers();
}

//Road 4 Quads
void drawRoad(void)
{
    // DRAW CURVED ROAD (Grey Quads)
    glColor3f(0.55f, 0.55f, 0.55f);
    glBegin(GL_QUADS);

    // Quad Segment 1
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.9f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-1.0f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.1f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-1.0f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.1f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.5f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.7f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.4f, har_percent));

    // Quad Segment 2
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.7f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.4f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.1f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.5f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.4f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.0f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.3f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.2f, har_percent));

    // Quad Segment 3
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.3f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.2f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.4f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.0f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.8f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.3f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.2f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.6f, har_percent));

    // Quad Segment 4
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.2f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.6f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.8f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.3f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(1.2f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.6f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.8f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.9f, har_percent));

    glEnd();

    // DRAW ROAD CENTER DASHED LINE
    glLineWidth(2.0f);
    glEnable(GL_LINE_STIPPLE);
    glLineStipple(3, 0xAAAA);
    glColor3f(1.0f, 1.0f, 1.0f);

    glBegin(GL_LINES);
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.50f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-1.00f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.30f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.45f, har_percent));

    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(-0.30f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(-0.45f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.05f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.10f, har_percent));

    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.05f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.10f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.50f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.45f, har_percent));

    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(0.50f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.45f, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(1.00f, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(0.75f, har_percent));
    glEnd();

    glDisable(GL_LINE_STIPPLE);
    glLineWidth(1.0f);
}

//6 milestones

void drawMilestones(void)
{
    drawMilestone(-0.85f, -0.60f);
    drawMilestone(-0.65f, -0.20f);
    drawMilestone(-0.45f, 0.15f);
    drawMilestone(-0.20f, 0.45f);
    drawMilestone(0.10f, 0.70f);
    drawMilestone(0.45f, 0.88f);
}

//Milestone shape
void drawMilestone(float cx, float cy)
{
    float w = 0.12f;  // half-width
    float h = 0.15f;  // half-height
    float th = 0.06f; // taper height for the top arch

    // 1. Milestone Base
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_POLYGON);
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(cx - w, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(cy - h, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(cx + w, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(cy - h, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(cx + w, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(cy + h - th, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(cx + w / 2, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(cy + h, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(cx - w / 2, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(cy + h, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(cx - w, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(cy + h - th, har_percent));
    glEnd();

    // 2. Milestone Border 
    glLineWidth(4.0f);
    glColor3f(1.0f, 0.85f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(cx - w, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(cy - h, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(cx + w, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(cy - h, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(cx + w, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(cy + h - th, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(cx + w / 2, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(cy + h, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(cx - w / 2, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(cy + h, har_percent));
    glVertex2f(har_xPosition + har_VALUE_FROM_PERCENT(cx - w, har_percent), har_yPosition + har_VALUE_FROM_PERCENT(cy + h - th, har_percent));
    glEnd();
    glLineWidth(1.0f);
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