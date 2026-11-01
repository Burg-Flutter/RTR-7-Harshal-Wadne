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

void Tila(void);

float yPosition = 0.0f;

int main(int argc, char *argv[])
{

    initialize();

<<<<<<< HEAD
    // Register callback functions
=======
>>>>>>> 03e17e6 (C assignment changes)
    glutReshapeFunc(resize);
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutMouseFunc(mouse);
    glutCloseFunc(uninitialize);

<<<<<<< HEAD
    // Start event loop
=======
>>>>>>> 03e17e6 (C assignment changes)
    glutMainLoop();

    return 0;
}

{

void drawParachute(float centerX, float centerY, float radius)
{

    printf("centre is at %f, %f\n", centerX, centerY);
    glBegin(GL_TRIANGLE_FAN);

    float x, y;

    glColor3f(0.902f, 0.624f, 0.222f);
    glVertex2f(centerX, centerY);
    {
        float angle = i * 3.14159f / 180.0f;
        x = centerX + (cos(angle) * radius * 0.6f); // x-axis
        y = centerY + (sin(angle) * radius + 0.8f); // y-axis
        glVertex2f(x, y);
    }

    glEnd();

    printf("centre is at %f, %f\n", centerX, centerY + radius);

    glBegin(GL_TRIANGLE_FAN);

    glColor3f(0.192f, 0.059f, 0.059f);

    glVertex2f(centerX, centerY + (radius * 2.5f));

    for (int i = 0; i <= 360; i++)
    {

        float angle = i * 3.14159f / 180.0f;

        float x = centerX + (cos(angle) * (radius / 8));
        float y = (centerY + radius * 2.5f) + (sin(angle) * (radius / 4));

        glVertex2f(x, y);
    }
    glEnd();
}
>>>>>>> 03e17e6 (C assignment changes)
void resize(int width, int height)
{
    if (height <= 0)
        height = 1;

    glViewport(0, 0, width, height);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
}

<<<<<<< HEAD

=======
>>>>>>> 03e17e6 (C assignment changes)
void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

<<<<<<< HEAD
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
=======
    // A

    // glBegin(GL_QUADS);
    // glColor3f(1.0f, 1.0f, 1.0f);

    // glVertex2f(-0.99f + xPosition, 0.6f + yPosition );
    // glVertex2f(-0.96f + xPosition, 0.6f + yPosition);
    // glVertex2f(-0.96f + xPosition, 0.2f + yPosition);
    // glVertex2f(-0.99f + xPosition, 0.2f + yPosition);

    // glVertex2f(-0.99f + xPosition, 0.6f + yPosition);
    // glVertex2f(-0.87f + xPosition, 0.6f + yPosition);
    // glVertex2f(-0.87f + xPosition, 0.55f + yPosition);
    // glVertex2f(-0.99f + xPosition, 0.55f + yPosition);

    // glVertex2f(-0.87f + xPosition, 0.6f + yPosition);
    // glVertex2f(-0.90f + xPosition, 0.6f + yPosition);
    // glVertex2f(-0.90f + xPosition, 0.2f + yPosition);
    // glVertex2f(-0.87f + xPosition, 0.2f + yPosition);

    // glVertex2f(-0.99f + xPosition, 0.42f + yPosition);
    // glVertex2f(-0.87f + xPosition, 0.42f + yPosition);
    // glVertex2f(-0.87f + xPosition, 0.38f + yPosition);
    // glVertex2f(-0.99f + xPosition, 0.38f + yPosition);

    // glEnd();

    ////// S

    // glBegin(GL_QUADS);

    // glColor3f(1.0f, 0.96f, 0.90f);

    // glVertex2f(-0.85f + xPosition, 0.60f + yPosition);
    // glVertex2f(-0.73f + xPosition, 0.60f + yPosition);
    // glVertex2f(-0.73f + xPosition, 0.55f + yPosition);
    // glVertex2f(-0.85f + xPosition, 0.55f + yPosition);

    // glVertex2f(-0.85f + xPosition, 0.60f + yPosition);
    // glVertex2f(-0.82f + xPosition, 0.60f + yPosition);
    // glVertex2f(-0.82f + xPosition, 0.40f + yPosition);
    // glVertex2f(-0.85f + xPosition, 0.40f + yPosition);

    // glVertex2f(-0.85f + xPosition, 0.425f + yPosition);
    // glVertex2f(-0.73f + xPosition, 0.425f + yPosition);
    // glVertex2f(-0.73f + xPosition, 0.375f + yPosition);
    // glVertex2f(-0.85f + xPosition, 0.375f + yPosition);

    // glVertex2f(-0.76f + xPosition, 0.40f + yPosition);
    // glVertex2f(-0.73f + xPosition, 0.40f + yPosition);
    // glVertex2f(-0.73f + xPosition, 0.20f + yPosition);
    // glVertex2f(-0.76f + xPosition, 0.20f + yPosition);

    // glVertex2f(-0.85f + xPosition, 0.25f + yPosition);
    // glVertex2f(-0.73f + xPosition, 0.25f + yPosition);
    // glVertex2f(-0.73f + xPosition, 0.20f + yPosition);
    // glVertex2f(-0.85f + xPosition, 0.20f + yPosition);

    // glEnd();

    //// T

    // glBegin(GL_QUADS);

    // glColor3f(1.0f, 0.92f, 0.80f);

    // glVertex2f(-0.71f + xPosition, 0.60f + yPosition);
    // glVertex2f(-0.59f + xPosition, 0.60f + yPosition);
    // glVertex2f(-0.59f + xPosition, 0.55f + yPosition);
    // glVertex2f(-0.71f + xPosition, 0.55f + yPosition);

    // glVertex2f(-0.65f + xPosition, 0.60f + yPosition);
    // glVertex2f(-0.62f + xPosition, 0.60f + yPosition);
    // glVertex2f(-0.62f + xPosition, 0.20f + yPosition);
    // glVertex2f(-0.65f + xPosition, 0.20f + yPosition);

    // glEnd();

    ////// R

    // glBegin(GL_QUADS);

    // glColor3f(1.0f, 0.88f, 0.70f);

    // glVertex2f(-0.57f + xPosition, 0.60f + yPosition);
    // glVertex2f(-0.54f + xPosition, 0.60f + yPosition);
    // glVertex2f(-0.54f + xPosition, 0.20f + yPosition);
    // glVertex2f(-0.57f + xPosition, 0.20f + yPosition);

    // glVertex2f(-0.57f + xPosition, 0.60f + yPosition);
    // glVertex2f(-0.45f + xPosition, 0.60f + yPosition);
    // glVertex2f(-0.45f + xPosition, 0.55f + yPosition);
    // glVertex2f(-0.57f + xPosition, 0.55f + yPosition);

    // glVertex2f(-0.57f + xPosition, 0.425f + yPosition);
    // glVertex2f(-0.45f + xPosition, 0.425f + yPosition);
    // glVertex2f(-0.45f + xPosition, 0.375f + yPosition);
    // glVertex2f(-0.57f + xPosition, 0.375f + yPosition);

    // glVertex2f(-0.48f + xPosition, 0.60f + yPosition);
    // glVertex2f(-0.45f + xPosition, 0.60f + yPosition);
    // glVertex2f(-0.45f + xPosition, 0.375f + yPosition);
    // glVertex2f(-0.48f + xPosition, 0.375f + yPosition);

    // glVertex2f(-0.54f + xPosition, 0.375f + yPosition);
    // glVertex2f(-0.50f + xPosition, 0.375f + yPosition);
    // glVertex2f(-0.44f + xPosition, 0.20f + yPosition);
    // glVertex2f(-0.48f + xPosition, 0.20f + yPosition);

    // glEnd();

    ////O

    // glBegin(GL_QUADS);

    // glColor3f(1.0f, 0.84f, 0.60f);

    // glVertex2f(-0.43f + xPosition, 0.60f + yPosition);
    // glVertex2f(-0.40f + xPosition, 0.60f + yPosition);
    // glVertex2f(-0.40f + xPosition, 0.20f + yPosition);
    // glVertex2f(-0.43f + xPosition, 0.20f + yPosition);

    // glVertex2f(-0.31f + xPosition, 0.60f + yPosition);
    // glVertex2f(-0.28f + xPosition, 0.60f + yPosition);
    // glVertex2f(-0.28f + xPosition, 0.20f + yPosition);
    // glVertex2f(-0.31f + xPosition, 0.20f + yPosition);

    // glVertex2f(-0.43f + xPosition, 0.60f + yPosition);
    // glVertex2f(-0.28f + xPosition, 0.60f + yPosition);
    // glVertex2f(-0.28f + xPosition, 0.55f + yPosition);
    // glVertex2f(-0.43f + xPosition, 0.55f + yPosition);

    // glVertex2f(-0.43f + xPosition, 0.25f + yPosition);
    // glVertex2f(-0.28f + xPosition, 0.25f + yPosition);
    // glVertex2f(-0.28f + xPosition, 0.20f + yPosition);
    // glVertex2f(-0.43f + xPosition, 0.20f + yPosition);

    // glEnd();

    //// M

    // glBegin(GL_QUADS);

    // glColor3f(1.0f, 0.80f, 0.50f);

    // glVertex2f(-0.26f + xPosition, 0.60f + yPosition);
    // glVertex2f(-0.23f + xPosition, 0.60f + yPosition);
    // glVertex2f(-0.23f + xPosition, 0.20f + yPosition);
    // glVertex2f(-0.26f + xPosition, 0.20f + yPosition);

    // glVertex2f(-0.26f + xPosition, 0.60f + yPosition);
    // glVertex2f(-0.09f + xPosition, 0.60f + yPosition);
    // glVertex2f(-0.09f + xPosition, 0.55f + yPosition);
    // glVertex2f(-0.26f + xPosition, 0.55f + yPosition);

    // glVertex2f(-0.09f + xPosition, 0.60f + yPosition);
    // glVertex2f(-0.06f + xPosition, 0.60f + yPosition);
    // glVertex2f(-0.06f + xPosition, 0.20f + yPosition);
    // glVertex2f(-0.09f + xPosition, 0.20f + yPosition);

    // glVertex2f(-0.17f + xPosition, 0.60f + yPosition);
    // glVertex2f(-0.14f + xPosition, 0.60f + yPosition);
    // glVertex2f(-0.14f + xPosition, 0.20f + yPosition);
    // glVertex2f(-0.17f + xPosition, 0.20f + yPosition);

    // glEnd();

    //// E

    // glBegin(GL_QUADS);

    // glColor3f(1.0f, 0.76f, 0.40f);

    // glVertex2f(-0.04f + xPosition, 0.60f + yPosition);
    // glVertex2f(-0.01f + xPosition, 0.60f + yPosition);
    // glVertex2f(-0.01f + xPosition, 0.20f + yPosition);
    // glVertex2f(-0.04f + xPosition, 0.20f + yPosition);

    // glVertex2f(-0.04f + xPosition, 0.60f + yPosition);
    // glVertex2f(0.08f + xPosition, 0.60f + yPosition);
    // glVertex2f(0.08f + xPosition, 0.55f + yPosition);
    // glVertex2f(-0.04f + xPosition, 0.55f + yPosition);

    // glVertex2f(-0.04f + xPosition, 0.425f + yPosition);
    // glVertex2f(0.06f + xPosition, 0.425f + yPosition);
    // glVertex2f(0.06f + xPosition, 0.375f + yPosition);
    // glVertex2f(-0.04f + xPosition, 0.375f + yPosition);

    // glVertex2f(-0.04f + xPosition, 0.25f + yPosition);
    // glVertex2f(0.08f + xPosition, 0.25f + yPosition);
    // glVertex2f(0.08f + xPosition, 0.20f + yPosition);
    // glVertex2f(-0.04f + xPosition, 0.20f + yPosition);

    // glEnd();

    //// D

    // glBegin(GL_QUADS);

    // glColor3f(1.0f, 0.72f, 0.30f);

    // glVertex2f(0.09f + xPosition, 0.60f + yPosition);
    // glVertex2f(0.12f + xPosition, 0.60f + yPosition);
    // glVertex2f(0.12f + xPosition, 0.20f + yPosition);
    // glVertex2f(0.09f + xPosition, 0.20f + yPosition);

    // glVertex2f(0.09f + xPosition, 0.60f + yPosition);
    // glVertex2f(0.21f + xPosition, 0.60f + yPosition);
    // glVertex2f(0.21f + xPosition, 0.55f + yPosition);
    // glVertex2f(0.09f + xPosition, 0.55f + yPosition);

    // glVertex2f(0.18f + xPosition, 0.60f + yPosition);
    // glVertex2f(0.21f + xPosition, 0.60f + yPosition);
    // glVertex2f(0.21f + xPosition, 0.20f + yPosition);
    // glVertex2f(0.18f + xPosition, 0.20f + yPosition);

    // glVertex2f(0.09f + xPosition, 0.25f + yPosition);
    // glVertex2f(0.21f + xPosition, 0.25f + yPosition);
    // glVertex2f(0.21f + xPosition, 0.20f + yPosition);
    // glVertex2f(0.09f + xPosition, 0.20f + yPosition);

    // glEnd();

    //// I

    // glBegin(GL_QUADS);

    // glColor3f(1.0f, 0.68f, 0.20f);

    // glVertex2f(0.22f + xPosition, 0.60f + yPosition);
    // glVertex2f(0.32f + xPosition, 0.60f + yPosition);
    // glVertex2f(0.32f + xPosition, 0.55f + yPosition);
    // glVertex2f(0.22f + xPosition, 0.55f + yPosition);

    // glVertex2f(0.255f + xPosition, 0.60f + yPosition);
    // glVertex2f(0.285f + xPosition, 0.60f + yPosition);
    // glVertex2f(0.285f + xPosition, 0.20f + yPosition);
    // glVertex2f(0.255f + xPosition, 0.20f + yPosition);

    // glVertex2f(0.22f + xPosition, 0.25f + yPosition);
    // glVertex2f(0.32f + xPosition, 0.25f + yPosition);
    // glVertex2f(0.32f + xPosition, 0.20f + yPosition);
    // glVertex2f(0.22f + xPosition, 0.20f + yPosition);

    // glEnd();

    //// C

    // glBegin(GL_QUADS);

    // glColor3f(1.0f, 0.64f, 0.10f);

    // glVertex2f(0.33f + xPosition, 0.60f + yPosition);
    // glVertex2f(0.36f + xPosition, 0.60f + yPosition);
    // glVertex2f(0.36f + xPosition, 0.20f + yPosition);
    // glVertex2f(0.33f + xPosition, 0.20f + yPosition);

    // glVertex2f(0.33f + xPosition, 0.60f + yPosition);
    // glVertex2f(0.45f + xPosition, 0.60f + yPosition);
    // glVertex2f(0.45f + xPosition, 0.55f + yPosition);
    // glVertex2f(0.33f + xPosition, 0.55f + yPosition);

    // glVertex2f(0.33f + xPosition, 0.25f + yPosition);
    // glVertex2f(0.45f + xPosition, 0.25f + yPosition);
    // glVertex2f(0.45f + xPosition, 0.20f + yPosition);
    // glVertex2f(0.33f + xPosition, 0.20f + yPosition);

    // glEnd();

    //// O

    // glBegin(GL_QUADS);

    // glColor3f(1.0f, 0.62f, 0.05f);

    // glVertex2f(0.46f + xPosition, 0.60f + yPosition);
    // glVertex2f(0.49f + xPosition, 0.60f + yPosition);
    // glVertex2f(0.49f + xPosition, 0.20f + yPosition);
    // glVertex2f(0.46f + xPosition, 0.20f + yPosition);

    // glVertex2f(0.58f + xPosition, 0.60f + yPosition);
    // glVertex2f(0.61f + xPosition, 0.60f + yPosition);
    // glVertex2f(0.61f + xPosition, 0.20f + yPosition);
    // glVertex2f(0.58f + xPosition, 0.20f + yPosition);

    // glVertex2f(0.46f + xPosition, 0.60f + yPosition);
    // glVertex2f(0.61f + xPosition, 0.60f + yPosition);
    // glVertex2f(0.61f + xPosition, 0.55f + yPosition);
    // glVertex2f(0.46f + xPosition, 0.55f + yPosition);

    // glVertex2f(0.46f + xPosition, 0.25f + yPosition);
    // glVertex2f(0.61f + xPosition, 0.25f + yPosition);
    // glVertex2f(0.61f + xPosition, 0.20f + yPosition);
    // glVertex2f(0.46f + xPosition, 0.20f + yPosition);

    // glEnd();

    //// M

    // glBegin(GL_QUADS);

    // glColor3f(1.0f, 0.60f, 0.02f);

    // glVertex2f(0.62f + xPosition, 0.60f + yPosition);
    // glVertex2f(0.65f + xPosition, 0.60f + yPosition);
    // glVertex2f(0.65f + xPosition, 0.20f + yPosition);
    // glVertex2f(0.62f + xPosition, 0.20f + yPosition);

    // glVertex2f(0.62f + xPosition, 0.60f + yPosition);
    // glVertex2f(0.80f + xPosition, 0.60f + yPosition);
    // glVertex2f(0.80f + xPosition, 0.55f + yPosition);
    // glVertex2f(0.62f + xPosition, 0.55f + yPosition);
    //
    // glVertex2f(0.80f + xPosition, 0.60f + yPosition);
    // glVertex2f(0.83f + xPosition, 0.60f + yPosition);
    // glVertex2f(0.83f + xPosition, 0.20f + yPosition);
    // glVertex2f(0.80f + xPosition, 0.20f + yPosition);

    // glVertex2f(0.71f + xPosition, 0.60f + yPosition);
    // glVertex2f(0.74f + xPosition, 0.60f + yPosition);
    // glVertex2f(0.74f + xPosition, 0.20f + yPosition);
    // glVertex2f(0.71f + xPosition, 0.20f + yPosition);

    // glEnd();

    //// P

    // glBegin(GL_QUADS);

    // glColor3f(1.0f, 0.60f, 0.00f);

    // glVertex2f(0.84f + xPosition, 0.60f + yPosition);
    // glVertex2f(0.87f + xPosition, 0.60f + yPosition);
    // glVertex2f(0.87f + xPosition, 0.20f + yPosition);
    // glVertex2f(0.84f + xPosition, 0.20f + yPosition);

    // glVertex2f(0.84f + xPosition, 0.60f + yPosition);
    // glVertex2f(0.96f + xPosition, 0.60f + yPosition);
    // glVertex2f(0.96f + xPosition, 0.55f + yPosition);
    // glVertex2f(0.84f + xPosition, 0.55f + yPosition);

    // glVertex2f(0.93f + xPosition, 0.60f + yPosition);
    // glVertex2f(0.96f + xPosition, 0.60f + yPosition);
    // glVertex2f(0.96f + xPosition, 0.375f + yPosition);
    // glVertex2f(0.93f + xPosition, 0.375f + yPosition);

    // glVertex2f(0.84f + xPosition, 0.425f + yPosition);
    // glVertex2f(0.96f + xPosition, 0.425f + yPosition);
    // glVertex2f(0.96f + xPosition, 0.375f + yPosition);
    // glVertex2f(0.84f + xPosition, 0.375f + yPosition);

    // glEnd();

    // R
    // glBegin(GL_QUADS);
    // glColor3f(1.0f, 0.50f, 0.0f);
    // glVertex2f(-0.42f + xPosition, 0.85f + yPosition);
    // glVertex2f(-0.39f + xPosition, 0.85f + yPosition);
    // glVertex2f(-0.39f + xPosition, 0.50f + yPosition);
    // glVertex2f(-0.42f + xPosition, 0.50f + yPosition);
    // glVertex2f(-0.42f + xPosition, 0.85f + yPosition);
    // glVertex2f(-0.30f + xPosition, 0.85f + yPosition);
    // glVertex2f(-0.30f + xPosition, 0.80f + yPosition);
    // glVertex2f(-0.42f + xPosition, 0.80f + yPosition);
    // glVertex2f(-0.42f + xPosition, 0.70f + yPosition);
    // glVertex2f(-0.30f + xPosition, 0.70f + yPosition);
    // glVertex2f(-0.30f + xPosition, 0.65f + yPosition);
    // glVertex2f(-0.42f + xPosition, 0.65f + yPosition);
    // glVertex2f(-0.33f + xPosition, 0.85f + yPosition);
    // glVertex2f(-0.30f + xPosition, 0.85f + yPosition);
    // glVertex2f(-0.30f + xPosition, 0.65f + yPosition);
    // glVertex2f(-0.33f + xPosition, 0.65f + yPosition);
    // glVertex2f(-0.39f + xPosition, 0.65f + yPosition);
    // glVertex2f(-0.36f + xPosition, 0.65f + yPosition);
    // glVertex2f(-0.30f + xPosition, 0.50f + yPosition);
    // glVertex2f(-0.33f + xPosition, 0.50f + yPosition);
    // glEnd();

    // // E
    // glBegin(GL_QUADS);
    // glColor3f(1.0f, 0.60f, 0.0f);
    // glVertex2f(-0.28f + xPosition, 0.85f + yPosition);
    // glVertex2f(-0.25f + xPosition, 0.85f + yPosition);
    // glVertex2f(-0.25f + xPosition, 0.50f + yPosition);
    // glVertex2f(-0.28f + xPosition, 0.50f + yPosition);
    // glVertex2f(-0.28f + xPosition, 0.85f + yPosition);
    // glVertex2f(-0.16f + xPosition, 0.85f + yPosition);
    // glVertex2f(-0.16f + xPosition, 0.80f + yPosition);
    // glVertex2f(-0.28f + xPosition, 0.80f + yPosition);
    // glVertex2f(-0.28f + xPosition, 0.70f + yPosition);
    // glVertex2f(-0.18f + xPosition, 0.70f + yPosition);
    // glVertex2f(-0.18f + xPosition, 0.65f + yPosition);
    // glVertex2f(-0.28f + xPosition, 0.65f + yPosition);
    // glVertex2f(-0.28f + xPosition, 0.55f + yPosition);
    // glVertex2f(-0.16f + xPosition, 0.55f + yPosition);
    // glVertex2f(-0.16f + xPosition, 0.50f + yPosition);
    // glVertex2f(-0.28f + xPosition, 0.50f + yPosition);
    // glEnd();

    // // N
    // glBegin(GL_QUADS);
    // glColor3f(1.0f, 0.40f, 0.0f);
    // glVertex2f(-0.14f + xPosition, 0.85f + yPosition);
    // glVertex2f(-0.11f + xPosition, 0.85f + yPosition);
    // glVertex2f(-0.11f + xPosition, 0.50f + yPosition);
    // glVertex2f(-0.14f + xPosition, 0.50f + yPosition);
    // glVertex2f(-0.05f + xPosition, 0.85f + yPosition);
    // glVertex2f(-0.02f + xPosition, 0.85f + yPosition);
    // glVertex2f(-0.02f + xPosition, 0.50f + yPosition);
    // glVertex2f(-0.05f + xPosition, 0.50f + yPosition);
    // glVertex2f(-0.11f + xPosition, 0.85f + yPosition);
    // glVertex2f(-0.08f + xPosition, 0.85f + yPosition);
    // glVertex2f(-0.05f + xPosition, 0.50f + yPosition);
    // glVertex2f(-0.08f + xPosition, 0.50f + yPosition);
    // glEnd();

    // // D
    // glBegin(GL_QUADS);
    // glColor3f(1.0f, 0.70f, 0.0f);
    // glVertex2f(0.00f + xPosition, 0.85f + yPosition);
    // glVertex2f(0.03f + xPosition, 0.85f + yPosition);
    // glVertex2f(0.03f + xPosition, 0.50f + yPosition);
    // glVertex2f(0.00f + xPosition, 0.50f + yPosition);
    // glVertex2f(0.00f + xPosition, 0.85f + yPosition);
    // glVertex2f(0.09f + xPosition, 0.85f + yPosition);
    // glVertex2f(0.09f + xPosition, 0.80f + yPosition);
    // glVertex2f(0.00f + xPosition, 0.80f + yPosition);
    // glVertex2f(0.00f + xPosition, 0.55f + yPosition);
    // glVertex2f(0.09f + xPosition, 0.55f + yPosition);
    // glVertex2f(0.09f + xPosition, 0.50f + yPosition);
    // glVertex2f(0.00f + xPosition, 0.50f + yPosition);
    // glVertex2f(0.09f + xPosition, 0.80f + yPosition);
    // glVertex2f(0.12f + xPosition, 0.80f + yPosition);
    // glVertex2f(0.12f + xPosition, 0.55f + yPosition);
    // glVertex2f(0.09f + xPosition, 0.55f + yPosition);
    // glEnd();

    // // E
    // glBegin(GL_QUADS);
    // glColor3f(1.0f, 0.30f, 0.0f);
    // glVertex2f(0.14f + xPosition, 0.85f + yPosition);
    // glVertex2f(0.17f + xPosition, 0.85f + yPosition);
    // glVertex2f(0.17f + xPosition, 0.50f + yPosition);
    // glVertex2f(0.14f + xPosition, 0.50f + yPosition);
    // glVertex2f(0.14f + xPosition, 0.85f + yPosition);
    // glVertex2f(0.26f + xPosition, 0.85f + yPosition);
    // glVertex2f(0.26f + xPosition, 0.80f + yPosition);
    // glVertex2f(0.14f + xPosition, 0.80f + yPosition);
    // glVertex2f(0.14f + xPosition, 0.70f + yPosition);
    // glVertex2f(0.24f + xPosition, 0.70f + yPosition);
    // glVertex2f(0.24f + xPosition, 0.65f + yPosition);
    // glVertex2f(0.14f + xPosition, 0.65f + yPosition);
    // glVertex2f(0.14f + xPosition, 0.55f + yPosition);
    // glVertex2f(0.26f + xPosition, 0.55f + yPosition);
    // glVertex2f(0.26f + xPosition, 0.50f + yPosition);
    // glVertex2f(0.14f + xPosition, 0.50f + yPosition);
    // glEnd();

    // // R
    // glBegin(GL_QUADS);
    // glColor3f(1.0f, 0.80f, 0.0f);
    // glVertex2f(0.28f + xPosition, 0.85f + yPosition);
    // glVertex2f(0.31f + xPosition, 0.85f + yPosition);
    // glVertex2f(0.31f + xPosition, 0.50f + yPosition);
    // glVertex2f(0.28f + xPosition, 0.50f + yPosition);
    // glVertex2f(0.28f + xPosition, 0.85f + yPosition);
    // glVertex2f(0.40f + xPosition, 0.85f + yPosition);
    // glVertex2f(0.40f + xPosition, 0.80f + yPosition);
    // glVertex2f(0.28f + xPosition, 0.80f + yPosition);
    // glVertex2f(0.28f + xPosition, 0.70f + yPosition);
    // glVertex2f(0.40f + xPosition, 0.70f + yPosition);
    // glVertex2f(0.40f + xPosition, 0.65f + yPosition);
    // glVertex2f(0.28f + xPosition, 0.65f + yPosition);
    // glVertex2f(0.37f + xPosition, 0.85f + yPosition);
    // glVertex2f(0.40f + xPosition, 0.85f + yPosition);
    // glVertex2f(0.40f + xPosition, 0.65f + yPosition);
    // glVertex2f(0.37f + xPosition, 0.65f + yPosition);
    // glVertex2f(0.31f + xPosition, 0.65f + yPosition);
    // glVertex2f(0.34f + xPosition, 0.65f + yPosition);
    // glVertex2f(0.40f + xPosition, 0.50f + yPosition);
    // glVertex2f(0.37f + xPosition, 0.50f + yPosition);
    // glEnd();

    // // G
     //glBegin(GL_QUADS);
     //glColor3f(1.0f, 0.55f, 0.0f);
     //glVertex2f(-0.35f + xPosition, 0.35f + yPosition);
     //glVertex2f(-0.23f + xPosition, 0.35f + yPosition);
     //glVertex2f(-0.23f + xPosition, 0.30f + yPosition);
     //glVertex2f(-0.35f + xPosition, 0.30f + yPosition);
     //glVertex2f(-0.35f + xPosition, 0.35f + yPosition);
     //glVertex2f(-0.32f + xPosition, 0.35f + yPosition);
     //glVertex2f(-0.32f + xPosition, 0.00f + yPosition);
     //glVertex2f(-0.35f + xPosition, 0.00f + yPosition);
     //glVertex2f(-0.35f + xPosition, 0.05f + yPosition);
     //glVertex2f(-0.23f + xPosition, 0.05f + yPosition);
     //glVertex2f(-0.23f + xPosition, 0.00f + yPosition);
     //glVertex2f(-0.35f + xPosition, 0.00f + yPosition);
     //glVertex2f(-0.26f + xPosition, 0.20f + yPosition);
     //glVertex2f(-0.23f + xPosition, 0.20f + yPosition);
     //glVertex2f(-0.23f + xPosition, 0.00f + yPosition);
     //glVertex2f(-0.26f + xPosition, 0.00f + yPosition);
     //glVertex2f(-0.27f + xPosition, 0.20f + yPosition);
     //glVertex2f(-0.23f + xPosition, 0.20f + yPosition);
     //glVertex2f(-0.23f + xPosition, 0.15f + yPosition);
     //glVertex2f(-0.27f + xPosition, 0.15f + yPosition);
     //glEnd();

    // // R
    // glBegin(GL_QUADS);
    // glColor3f(1.0f, 0.45f, 0.0f);
    // glVertex2f(-0.21f + xPosition, 0.35f + yPosition);
    // glVertex2f(-0.18f + xPosition, 0.35f + yPosition);
    // glVertex2f(-0.18f + xPosition, 0.00f + yPosition);
    // glVertex2f(-0.21f + xPosition, 0.00f + yPosition);
    // glVertex2f(-0.21f + xPosition, 0.35f + yPosition);
    // glVertex2f(-0.09f + xPosition, 0.35f + yPosition);
    // glVertex2f(-0.09f + xPosition, 0.30f + yPosition);
    // glVertex2f(-0.21f + xPosition, 0.30f + yPosition);
    // glVertex2f(-0.21f + xPosition, 0.20f + yPosition);
    // glVertex2f(-0.09f + xPosition, 0.20f + yPosition);
    // glVertex2f(-0.09f + xPosition, 0.15f + yPosition);
    // glVertex2f(-0.21f + xPosition, 0.15f + yPosition);
    // glVertex2f(-0.12f + xPosition, 0.35f + yPosition);
    // glVertex2f(-0.09f + xPosition, 0.35f + yPosition);
    // glVertex2f(-0.09f + xPosition, 0.15f + yPosition);
    // glVertex2f(-0.12f + xPosition, 0.15f + yPosition);
    // glVertex2f(-0.18f + xPosition, 0.15f + yPosition);
    // glVertex2f(-0.15f + xPosition, 0.15f + yPosition);
    // glVertex2f(-0.09f + xPosition, 0.00f + yPosition);
    // glVertex2f(-0.12f + xPosition, 0.00f + yPosition);
    // glEnd();

    // // O
    // glBegin(GL_QUADS);
    // glColor3f(1.0f, 0.65f, 0.0f);
    // glVertex2f(-0.07f + xPosition, 0.35f + yPosition);
    // glVertex2f(-0.04f + xPosition, 0.35f + yPosition);
    // glVertex2f(-0.04f + xPosition, 0.00f + yPosition);
    // glVertex2f(-0.07f + xPosition, 0.00f + yPosition);
    // glVertex2f(0.02f + xPosition, 0.35f + yPosition);
    // glVertex2f(0.05f + xPosition, 0.35f + yPosition);
    // glVertex2f(0.05f + xPosition, 0.00f + yPosition);
    // glVertex2f(0.02f + xPosition, 0.00f + yPosition);
    // glVertex2f(-0.07f + xPosition, 0.35f + yPosition);
    // glVertex2f(0.05f + xPosition, 0.35f + yPosition);
    // glVertex2f(0.05f + xPosition, 0.30f + yPosition);
    // glVertex2f(-0.07f + xPosition, 0.30f + yPosition);
    // glVertex2f(-0.07f + xPosition, 0.05f + yPosition);
    // glVertex2f(0.05f + xPosition, 0.05f + yPosition);
    // glVertex2f(0.05f + xPosition, 0.00f + yPosition);
    // glVertex2f(-0.07f + xPosition, 0.00f + yPosition);
    // glEnd();

    // // U
    // glBegin(GL_QUADS);
    // glColor3f(1.0f, 0.35f, 0.0f);
    // glVertex2f(0.07f + xPosition, 0.35f + yPosition);
    // glVertex2f(0.10f + xPosition, 0.35f + yPosition);
    // glVertex2f(0.10f + xPosition, 0.00f + yPosition);
    // glVertex2f(0.07f + xPosition, 0.00f + yPosition);
    // glVertex2f(0.16f + xPosition, 0.35f + yPosition);
    // glVertex2f(0.19f + xPosition, 0.35f + yPosition);
    // glVertex2f(0.19f + xPosition, 0.00f + yPosition);
    // glVertex2f(0.16f + xPosition, 0.00f + yPosition);
    // glVertex2f(0.07f + xPosition, 0.05f + yPosition);
    // glVertex2f(0.19f + xPosition, 0.05f + yPosition);
    // glVertex2f(0.19f + xPosition, 0.00f + yPosition);
    // glVertex2f(0.07f + xPosition, 0.00f + yPosition);
    // glEnd();

    // // P
    // glBegin(GL_QUADS);
    // glColor3f(1.0f, 0.75f, 0.0f);
    // glVertex2f(0.21f + xPosition, 0.35f + yPosition);
    // glVertex2f(0.24f + xPosition, 0.35f + yPosition);
    // glVertex2f(0.24f + xPosition, 0.00f + yPosition);
    // glVertex2f(0.21f + xPosition, 0.00f + yPosition);
    // glVertex2f(0.21f + xPosition, 0.35f + yPosition);
    // glVertex2f(0.33f + xPosition, 0.35f + yPosition);
    // glVertex2f(0.33f + xPosition, 0.30f + yPosition);
    // glVertex2f(0.21f + xPosition, 0.30f + yPosition);
    // glVertex2f(0.21f + xPosition, 0.20f + yPosition);
    // glVertex2f(0.33f + xPosition, 0.20f + yPosition);
    // glVertex2f(0.33f + xPosition, 0.15f + yPosition);
    // glVertex2f(0.21f + xPosition, 0.15f + yPosition);
    // glVertex2f(0.30f + xPosition, 0.35f + yPosition);
    // glVertex2f(0.33f + xPosition, 0.35f + yPosition);
    // glVertex2f(0.33f + xPosition, 0.15f + yPosition);
    // glVertex2f(0.30f + xPosition, 0.15f + yPosition);
    // glEnd();

    // // P
    // glBegin(GL_QUADS);
    // glColor3f(1.0f, 0.25f, 0.0f);
    // glVertex2f(-0.56f + xPosition, -0.15f + yPosition);
    // glVertex2f(-0.53f + xPosition, -0.15f + yPosition);
    // glVertex2f(-0.53f + xPosition, -0.50f + yPosition);
    // glVertex2f(-0.56f + xPosition, -0.50f + yPosition);
    // glVertex2f(-0.56f + xPosition, -0.15f + yPosition);
    // glVertex2f(-0.44f + xPosition, -0.15f + yPosition);
    // glVertex2f(-0.44f + xPosition, -0.20f + yPosition);
    // glVertex2f(-0.56f + xPosition, -0.20f + yPosition);
    // glVertex2f(-0.56f + xPosition, -0.30f + yPosition);
    // glVertex2f(-0.44f + xPosition, -0.30f + yPosition);
    // glVertex2f(-0.44f + xPosition, -0.35f + yPosition);
    // glVertex2f(-0.56f + xPosition, -0.35f + yPosition);
    // glVertex2f(-0.47f + xPosition, -0.15f + yPosition);
    // glVertex2f(-0.44f + xPosition, -0.15f + yPosition);
    // glVertex2f(-0.44f + xPosition, -0.35f + yPosition);
    // glVertex2f(-0.47f + xPosition, -0.35f + yPosition);
    // glEnd();

    // // R
    // glBegin(GL_QUADS);
    // glColor3f(1.0f, 0.85f, 0.0f);
    // glVertex2f(-0.42f + xPosition, -0.15f + yPosition);
    // glVertex2f(-0.39f + xPosition, -0.15f + yPosition);
    // glVertex2f(-0.39f + xPosition, -0.50f + yPosition);
    // glVertex2f(-0.42f + xPosition, -0.50f + yPosition);
    // glVertex2f(-0.42f + xPosition, -0.15f + yPosition);
    // glVertex2f(-0.30f + xPosition, -0.15f + yPosition);
    // glVertex2f(-0.30f + xPosition, -0.20f + yPosition);
    // glVertex2f(-0.42f + xPosition, -0.20f + yPosition);
    // glVertex2f(-0.42f + xPosition, -0.30f + yPosition);
    // glVertex2f(-0.30f + xPosition, -0.30f + yPosition);
    // glVertex2f(-0.30f + xPosition, -0.35f + yPosition);
    // glVertex2f(-0.42f + xPosition, -0.35f + yPosition);
    // glVertex2f(-0.33f + xPosition, -0.15f + yPosition);
    // glVertex2f(-0.30f + xPosition, -0.15f + yPosition);
    // glVertex2f(-0.30f + xPosition, -0.35f + yPosition);
    // glVertex2f(-0.33f + xPosition, -0.35f + yPosition);
    // glVertex2f(-0.39f + xPosition, -0.35f + yPosition);
    // glVertex2f(-0.36f + xPosition, -0.35f + yPosition);
    // glVertex2f(-0.30f + xPosition, -0.50f + yPosition);
    // glVertex2f(-0.33f + xPosition, -0.50f + yPosition);
    // glEnd();

    // // E
    // glBegin(GL_QUADS);
    // glColor3f(1.0f, 0.50f, 0.0f);
    // glVertex2f(-0.28f + xPosition, -0.15f + yPosition);
    // glVertex2f(-0.25f + xPosition, -0.15f + yPosition);
    // glVertex2f(-0.25f + xPosition, -0.50f + yPosition);
    // glVertex2f(-0.28f + xPosition, -0.50f + yPosition);
    // glVertex2f(-0.28f + xPosition, -0.15f + yPosition);
    // glVertex2f(-0.16f + xPosition, -0.15f + yPosition);
    // glVertex2f(-0.16f + xPosition, -0.20f + yPosition);
    // glVertex2f(-0.28f + xPosition, -0.20f + yPosition);
    // glVertex2f(-0.28f + xPosition, -0.30f + yPosition);
    // glVertex2f(-0.18f + xPosition, -0.30f + yPosition);
    // glVertex2f(-0.18f + xPosition, -0.35f + yPosition);
    // glVertex2f(-0.28f + xPosition, -0.35f + yPosition);
    // glVertex2f(-0.28f + xPosition, -0.45f + yPosition);
    // glVertex2f(-0.16f + xPosition, -0.45f + yPosition);
    // glVertex2f(-0.16f + xPosition, -0.50f + yPosition);
    // glVertex2f(-0.28f + xPosition, -0.50f + yPosition);
    // glEnd();

    // // S
    // glBegin(GL_QUADS);
    // glColor3f(1.0f, 0.62f, 0.0f);
    // glVertex2f(-0.14f + xPosition, -0.15f + yPosition);
    // glVertex2f(-0.02f + xPosition, -0.15f + yPosition);
    // glVertex2f(-0.02f + xPosition, -0.20f + yPosition);
    // glVertex2f(-0.14f + xPosition, -0.20f + yPosition);
    // glVertex2f(-0.14f + xPosition, -0.15f + yPosition);
    // glVertex2f(-0.11f + xPosition, -0.15f + yPosition);
    // glVertex2f(-0.11f + xPosition, -0.35f + yPosition);
    // glVertex2f(-0.14f + xPosition, -0.35f + yPosition);
    // glVertex2f(-0.14f + xPosition, -0.30f + yPosition);
    // glVertex2f(-0.02f + xPosition, -0.30f + yPosition);
    // glVertex2f(-0.02f + xPosition, -0.35f + yPosition);
    // glVertex2f(-0.14f + xPosition, -0.35f + yPosition);
    // glVertex2f(-0.05f + xPosition, -0.35f + yPosition);
    // glVertex2f(-0.02f + xPosition, -0.35f + yPosition);
    // glVertex2f(-0.02f + xPosition, -0.50f + yPosition);
    // glVertex2f(-0.05f + xPosition, -0.50f + yPosition);
    // glVertex2f(-0.14f + xPosition, -0.45f + yPosition);
    // glVertex2f(-0.02f + xPosition, -0.45f + yPosition);
    // glVertex2f(-0.02f + xPosition, -0.50f + yPosition);
    // glVertex2f(-0.14f + xPosition, -0.50f + yPosition);
    // glEnd();

    // // E
    // glBegin(GL_QUADS);
    // glColor3f(1.0f, 0.42f, 0.0f);
    // glVertex2f(0.00f + xPosition, -0.15f + yPosition);
    // glVertex2f(0.03f + xPosition, -0.15f + yPosition);
    // glVertex2f(0.03f + xPosition, -0.50f + yPosition);
    // glVertex2f(0.00f + xPosition, -0.50f + yPosition);
    // glVertex2f(0.00f + xPosition, -0.15f + yPosition);
    // glVertex2f(0.12f + xPosition, -0.15f + yPosition);
    // glVertex2f(0.12f + xPosition, -0.20f + yPosition);
    // glVertex2f(0.00f + xPosition, -0.20f + yPosition);
    // glVertex2f(0.00f + xPosition, -0.30f + yPosition);
    // glVertex2f(0.10f + xPosition, -0.30f + yPosition);
    // glVertex2f(0.10f + xPosition, -0.35f + yPosition);
    // glVertex2f(0.00f + xPosition, -0.35f + yPosition);
    // glVertex2f(0.00f + xPosition, -0.45f + yPosition);
    // glVertex2f(0.12f + xPosition, -0.45f + yPosition);
    // glVertex2f(0.12f + xPosition, -0.50f + yPosition);
    // glVertex2f(0.00f + xPosition, -0.50f + yPosition);
    // glEnd();

    // // N
    // glBegin(GL_QUADS);
    // glColor3f(1.0f, 0.72f, 0.0f);
    // glVertex2f(0.14f + xPosition, -0.15f + yPosition);
    // glVertex2f(0.17f + xPosition, -0.15f + yPosition);
    // glVertex2f(0.17f + xPosition, -0.50f + yPosition);
    // glVertex2f(0.14f + xPosition, -0.50f + yPosition);
    // glVertex2f(0.23f + xPosition, -0.15f + yPosition);
    // glVertex2f(0.26f + xPosition, -0.15f + yPosition);
    // glVertex2f(0.26f + xPosition, -0.50f + yPosition);
    // glVertex2f(0.23f + xPosition, -0.50f + yPosition);
    // glVertex2f(0.17f + xPosition, -0.15f + yPosition);
    // glVertex2f(0.20f + xPosition, -0.15f + yPosition);
    // glVertex2f(0.23f + xPosition, -0.50f + yPosition);
    // glVertex2f(0.20f + xPosition, -0.50f + yPosition);
    // glEnd();

    // // T
    // glBegin(GL_QUADS);
    // glColor3f(1.0f, 0.32f, 0.0f);
    // glVertex2f(0.28f + xPosition, -0.15f + yPosition);
    // glVertex2f(0.40f + xPosition, -0.15f + yPosition);
    // glVertex2f(0.40f + xPosition, -0.20f + yPosition);
    // glVertex2f(0.28f + xPosition, -0.20f + yPosition);
    // glVertex2f(0.325f + xPosition, -0.15f + yPosition);
    // glVertex2f(0.355f + xPosition, -0.15f + yPosition);
    // glVertex2f(0.355f + xPosition, -0.50f + yPosition);
    // glVertex2f(0.325f + xPosition, -0.50f + yPosition);
    // glEnd();

    // // S
    // glBegin(GL_QUADS);
    // glColor3f(1.0f, 0.82f, 0.0f);
    // glVertex2f(0.42f + xPosition, -0.15f + yPosition);
    // glVertex2f(0.54f + xPosition, -0.15f + yPosition);
    // glVertex2f(0.54f + xPosition, -0.20f + yPosition);
    // glVertex2f(0.42f + xPosition, -0.20f + yPosition);
    // glVertex2f(0.42f + xPosition, -0.15f + yPosition);
    // glVertex2f(0.45f + xPosition, -0.15f + yPosition);
    // glVertex2f(0.45f + xPosition, -0.35f + yPosition);
    // glVertex2f(0.42f + xPosition, -0.35f + yPosition);
    // glVertex2f(0.42f + xPosition, -0.30f + yPosition);
    // glVertex2f(0.54f + xPosition, -0.30f + yPosition);
    // glVertex2f(0.54f + xPosition, -0.35f + yPosition);
    // glVertex2f(0.42f + xPosition, -0.35f + yPosition);
    // glVertex2f(0.51f + xPosition, -0.35f + yPosition);
    // glVertex2f(0.54f + xPosition, -0.35f + yPosition);
    // glVertex2f(0.54f + xPosition, -0.50f + yPosition);
    // glVertex2f(0.51f + xPosition, -0.50f + yPosition);
    // glVertex2f(0.42f + xPosition, -0.45f + yPosition);
    // glVertex2f(0.54f + xPosition, -0.45f + yPosition);
    // glVertex2f(0.54f + xPosition, -0.50f + yPosition);
    // glVertex2f(0.42f + xPosition, -0.50f + yPosition);
    // glEnd();

    glBegin(GL_QUADS);
    glColor3f(1.0f, 0.50f, 0.00f);
    glVertex2f(-0.54f + xPosition, 0.47f + yPosition);
    glVertex2f(0.08f + xPosition, 0.47f + yPosition);
    glVertex2f(0.08f + xPosition, 0.42f + yPosition);
    glVertex2f(-0.54f + xPosition, 0.42f + yPosition);
    glEnd();

    glBegin(GL_QUADS);

    glVertex2f(-0.47f + xPosition, 0.46f + yPosition);
    glVertex2f(-0.42f + xPosition, 0.46f + yPosition);
    glVertex2f(-0.42f + xPosition, -0.09f + yPosition);
    glVertex2f(-0.47f + xPosition, -0.09f + yPosition);
>>>>>>> 03e17e6 (C assignment changes)

    glEnd();

    glBegin(GL_QUADS);

<<<<<<< HEAD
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

    
=======
    glVertex2f(-0.66f + xPosition, 0.34f + yPosition);
    glVertex2f(-0.47f + xPosition, 0.34f + yPosition);
    glVertex2f(-0.47f + xPosition, 0.29f + yPosition);
    glVertex2f(-0.66f + xPosition, 0.29f + yPosition);

    glEnd();

    glBegin(GL_QUADS);

    glVertex2f(-0.66f + xPosition, 0.34f + yPosition);
    glVertex2f(-0.62f + xPosition, 0.34f + yPosition);
    glVertex2f(-0.62f + xPosition, -0.03f + yPosition);
    glVertex2f(-0.66f + xPosition, -0.03f + yPosition);

    glBegin(GL_QUADS);

    glVertex2f(-0.66f + xPosition, -0.03f + yPosition);
    glVertex2f(-0.47f + xPosition, -0.03f + yPosition);
    glVertex2f(-0.47f + xPosition, -0.08f + yPosition);
    glVertex2f(-0.66f + xPosition, -0.08f + yPosition);

    glEnd();

    glBegin(GL_QUADS);

    glVertex2f(-0.35f + xPosition, 0.46f + yPosition);
    glVertex2f(-0.30f + xPosition, 0.46f + yPosition);
    glVertex2f(-0.30f + xPosition, -0.09f + yPosition);
    glVertex2f(-0.35f + xPosition, -0.09f + yPosition);

    glEnd();

    glBegin(GL_QUADS);

    glVertex2f(-0.11f + xPosition, 0.46f + yPosition);
    glVertex2f(-0.06f + xPosition, 0.46f + yPosition);
    glVertex2f(-0.06f + xPosition, 0.12f + yPosition);
    glVertex2f(-0.11f + xPosition, 0.12f + yPosition);

    glEnd();
    glBegin(GL_QUADS);

    glVertex2f(-0.21f + xPosition, 0.12f + yPosition);
    glVertex2f(-0.06f + xPosition, 0.12f + yPosition);
    glVertex2f(-0.06f + xPosition, 0.07f + yPosition);
    glVertex2f(-0.21f + xPosition, 0.07f + yPosition);

    glEnd();

    glBegin(GL_QUADS);

    glVertex2f(-0.21f + xPosition, 0.08f + yPosition);
    glVertex2f(-0.17f + xPosition, 0.08f + yPosition);
    glVertex2f(-0.07f + xPosition, -0.12f + yPosition);
    glVertex2f(-0.11f + xPosition, -0.12f + yPosition);

    glEnd();

    glBegin(GL_QUADS);

    glVertex2f(-0.01f + xPosition, 0.46f + yPosition);
    glVertex2f(0.04f + xPosition, 0.46f + yPosition);
    glVertex2f(0.04f + xPosition, -0.09f + yPosition);
    glVertex2f(-0.01f + xPosition, -0.09f + yPosition);

    glEnd();

    drawParachute(0.15f, 0.35f, 0.4f);
>>>>>>> 03e17e6 (C assignment changes)

    glutSwapBuffers();
}

void keyboard(unsigned char key, int x, int y)
{
    switch (key)
    {
<<<<<<< HEAD
    case 27: // ESC key
=======
    case 27:
>>>>>>> 03e17e6 (C assignment changes)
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
<<<<<<< HEAD
    // Cleanup if needed
}
=======
}
>>>>>>> 03e17e6 (C assignment changes)
