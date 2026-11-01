#include <stdio.h>
#include <windows.h>
#include <stdlib.h>
#include <math.h>

#include <gl/GL.h>
#include <gl/glu.h>

//extern float AashramMove;

void drawSmallPillars(float xOffset)
{
    glBegin(GL_QUADS);

    glColor3f(0.4f, 0.2f, 0.1f);

    glVertex3f(0.61f + xOffset, 0.27f, 0.0f);
    glVertex3f(0.61f + xOffset, 0.22f, 0.0f);
    glVertex3f(0.58f + xOffset, 0.22f, 0.0f);
    glVertex3f(0.58f + xOffset, 0.27f, 0.0f);

    glEnd();
}
void drawSmallwalls(float xOffset)
{
    glBegin(GL_QUADS);

    glColor3f(0.99f, 0.94f, 0.7f);

    glVertex3f(0.58f + xOffset, 0.22f, 0.0f);
    glVertex3f(0.58f + xOffset, 0.27f, 0.0f);
    glVertex3f(0.20f + xOffset, 0.27f, 0.0f);
    glVertex3f(0.20f + xOffset, 0.22f, 0.0f);

    glEnd();
}
void drawBigPillars(float xOffset)
{
    glBegin(GL_QUADS);

    glColor3f(0.4f, 0.2f, 0.1f);

    glVertex3f(0.27f + xOffset, 0.14f, 0.0f);
    glVertex3f(0.27f + xOffset, -0.1f, 0.0f);
    glVertex3f(0.24f + xOffset, -0.1f, 0.0f);
    glVertex3f(0.24f + xOffset, 0.14f, 0.0f);

    glEnd();
}
void drawInnerQuad(float xOffset)
{
    glBegin(GL_QUADS);

    glColor3f(0.42f, 0.22f, 0.10f);

    glVertex3f(-0.151f + xOffset, -0.56f, 0.0f);
    glVertex3f(-0.151f + xOffset, -0.46f, 0.0f);
    glVertex3f(-0.105f + xOffset, -0.46f, 0.0f);
    glVertex3f(-0.105f + xOffset, -0.56f, 0.0f);

    glEnd();
}


void drawGroundFloor(void)
{

    glBegin(GL_QUADS);

    glColor3f(0.99f, 0.94f, 0.7f);

    glVertex3f(0.68f, -0.14f, 0.0f);
    glVertex3f(0.68f, -0.6f, 0.0f);
    glVertex3f(-0.68f, -0.6f, 0.0f);
    glVertex3f(-0.68f, -0.14f, 0.0f);

    glEnd();


    glBegin(GL_QUADS);

    glColor3f(0.94f, 0.94f, 0.94f);

    glVertex3f(-0.60f, -0.58f, 0.0f);
    glVertex3f(-0.60f, -0.22f, 0.0f);
    glVertex3f(-0.35f, -0.22f, 0.0f);
    glVertex3f(-0.35f, -0.58f, 0.0f);

    glEnd();


    glBegin(GL_QUADS);

    glColor3f(0.94f, 0.94f, 0.94f);

    glVertex3f(0.60f, -0.58f, 0.0f);
    glVertex3f(0.60f, -0.22f, 0.0f);
    glVertex3f(0.35f, -0.22f, 0.0f);
    glVertex3f(0.35f, -0.58f, 0.0f);

    glEnd();


    glLineWidth(12.0f);

    glBegin(GL_LINES);

    glColor3f(0.7f, 0.5f, 0.3f);

    glVertex3f(-0.72f, -0.6f, 0.0f);
    glVertex3f(0.72f, -0.6f, 0.0f);

    glEnd();


    glLineWidth(5.0f);

    glBegin(GL_LINES);

    glColor3f(0.54f, 0.35f, 0.16f);

    glVertex3f(-0.72f, -0.5f, 0.0f);
    glVertex3f(0.72f, -0.5f, 0.0f);

    glEnd();


    for (float x = -0.7f; x < 0.74f; x += 0.04f)
    {
        glBegin(GL_LINES);

        glColor3f(0.54f, 0.35f, 0.16f);

        glVertex3f(x, -0.5f, 0.0f);
        glVertex3f(x, -0.6f, 0.0f);

        glEnd();
    }


    glColor3f(0.95f, 0.91f, 0.80f);

    glBegin(GL_QUADS);

    glVertex3f(-0.23f, -0.58f, 0.0f);
    glVertex3f(-0.23f, -0.12f, 0.0f);
    glVertex3f(0.23f, -0.12f, 0.0f);
    glVertex3f(0.23f, -0.58f, 0.0f);

    glEnd();



    glColor3f(0.92f, 0.86f, 0.72f);

    glBegin(GL_QUADS);

    glVertex3f(-0.24f, -0.18f, 0.0f);
    glVertex3f(-0.24f, -0.10f, 0.0f);
    glVertex3f(0.24f, -0.10f, 0.0f);
    glVertex3f(0.24f, -0.18f, 0.0f);

    glEnd();


    glColor3f(0.42f, 0.22f, 0.10f);

    glBegin(GL_TRIANGLE_FAN);

    glVertex3f(0.0f, -0.28f, 0.0f);

    for (int i = 0; i <= 180; i++)
    {
        float angle = i * 3.1415926f / 180.0f;

        float x = 0.18f * cos(angle);
        float y = 0.08f * sin(angle);

        glVertex3f(x, -0.28f + y, 0.0f);
    }

    glEnd();


    glBegin(GL_QUADS);

    glVertex3f(-0.18f, -0.59f, 0.0f);
    glVertex3f(-0.18f, -0.28f, 0.0f);
    glVertex3f(0.18f, -0.28f, 0.0f);
    glVertex3f(0.18f, -0.59f, 0.0f);

    glEnd();


    glColor3f(0.92f, 0.86f, 0.72f);

    glBegin(GL_TRIANGLE_FAN);

    glVertex3f(0.0f, -0.33f, 0.0f);

    for (int i = 0; i <= 180; i++)
    {
        float angle = i * 3.1415926f / 180.0f;

        float x = 0.16f * cos(angle);
        float y = 0.08f * sin(angle);

        glVertex3f(x, -0.33f + y, 0.0f);
    }

    glEnd();


    // Door middle section

    glBegin(GL_QUADS);

    glVertex3f(-0.16f, -0.42f, 0.0f);
    glVertex3f(-0.16f, -0.33f, 0.0f);
    glVertex3f(0.16f, -0.33f, 0.0f);
    glVertex3f(0.16f, -0.42f, 0.0f);

    glEnd();


    // Door lower section

    glBegin(GL_QUADS);

    glVertex3f(-0.16f, -0.57f, 0.0f);
    glVertex3f(-0.16f, -0.45f, 0.0f);
    glVertex3f(0.16f, -0.45f, 0.0f);
    glVertex3f(0.16f, -0.57f, 0.0f);

    glEnd();


    glLineWidth(18.0f);

    glBegin(GL_LINES);

    glColor3f(0.42f, 0.22f, 0.10f);

    glVertex3f(0.0f, -0.22f, 0.0f);
    glVertex3f(0.0f, -0.57f, 0.0f);

    glEnd();


    glLineWidth(10.0f);

    glBegin(GL_LINES);

    glColor3f(0.42f, 0.22f, 0.10f);

    glVertex3f(0.085f, -0.26f, 0.0f);
    glVertex3f(0.085f, -0.57f, 0.0f);

    glEnd();


    glBegin(GL_LINES);

    glColor3f(0.42f, 0.22f, 0.10f);

    glVertex3f(-0.085f, -0.26f, 0.0f);
    glVertex3f(-0.085f, -0.57f, 0.0f);

    glEnd();


    glLineWidth(3.0f);

    glBegin(GL_LINES);

    glColor3f(0.0f, 0.0f, 0.0f);

    glVertex3f(-0.015f, -0.435f, 0.0f);
    glVertex3f(0.015f, -0.435f, 0.0f);

    glEnd();


    glPointSize(8.0f);

    glBegin(GL_POINTS);

    glVertex3f(0.0f, -0.435f, 0.0f);

    glEnd();


    drawInnerQuad(0.0f);
    drawInnerQuad(0.082f);
    drawInnerQuad(0.174f);
    drawInnerQuad(0.256f);
}


void drawFirstFloorRailings(void)
{
    glLineWidth(5.0f);

    glBegin(GL_LINES);

    glColor3f(0.54f, 0.35f, 0.16f);

    glVertex3f(-0.71f, -0.02f, 0.0f);
    glVertex3f(0.71f, -0.02f, 0.0f);

    glEnd();


    for (float x = -0.7f; x < 0.74f; x += 0.04f)
    {
        glBegin(GL_LINES);

        glColor3f(0.54f, 0.35f, 0.16f);

        glVertex3f(x, -0.02f, 0.0f);
        glVertex3f(x, -0.10f, 0.0f);

        glEnd();
    }
}



void drawUpperRoof(void)
{

    glBegin(GL_QUADS);

    glColor3f(0.54f, 0.35f, 0.16f);

    glVertex3f(0.53f, 0.35f, 0.0f);
    glVertex3f(0.63f, 0.27f, 0.0f);
    glVertex3f(-0.63f, 0.27f, 0.0f);
    glVertex3f(-0.53f, 0.35f, 0.0f);

    glEnd();



    drawSmallPillars(0.0f);
    drawSmallwalls(0.0f);

    drawSmallPillars(-0.37f);
    drawSmallwalls(-0.37f);

    drawSmallPillars(-0.78f);
    drawSmallwalls(-0.78f);

    drawSmallPillars(-1.17f);



    glBegin(GL_QUADS);

    glColor3f(0.54f, 0.35f, 0.16f);

    glVertex3f(0.63f, 0.22f, 0.0f);
    glVertex3f(0.7f, 0.13f, 0.0f);
    glVertex3f(-0.7f, 0.13f, 0.0f);
    glVertex3f(-0.63f, 0.22f, 0.0f);

    glEnd();


    glBegin(GL_TRIANGLES);

    glColor3f(0.7f, 0.5f, 0.3f);

    glVertex3f(0.0f, 0.3f, 0.0f);
    glVertex3f(0.33f, 0.14f, 0.0f);
    glVertex3f(-0.33f, 0.14f, 0.0f);

    glEnd();



    glLineWidth(12.0f);

    glBegin(GL_LINES);

    glColor3f(0.7f, 0.5f, 0.3f);

    glVertex3f(-0.72f, -0.12f, 0.0f);
    glVertex3f(0.72f, -0.12f, 0.0f);

    glEnd();


    glLineWidth(25.0f);

    glBegin(GL_LINES);

    glColor3f(0.4f, 0.2f, 0.1f);

    glVertex3f(-0.65f, 0.13f, 0.0f);
    glVertex3f(-0.65f, -0.10f, 0.0f);

    glEnd();



    glBegin(GL_LINES);

    glColor3f(0.4f, 0.2f, 0.1f);

    glVertex3f(0.65f, 0.13f, 0.0f);
    glVertex3f(0.65f, -0.10f, 0.0f);

    glEnd();


    glBegin(GL_QUADS);

    glColor3f(0.99f, 0.94f, 0.7f);

    glVertex3f(0.65f, 0.13f, 0.0f);
    glVertex3f(0.65f, -0.10f, 0.0f);
    glVertex3f(-0.65f, -0.10f, 0.0f);
    glVertex3f(-0.65f, 0.13f, 0.0f);

    glEnd();



    glLineWidth(3.0f);

    glColor3f(0.3f, 0.15f, 0.05f);

    // Right window

    glBegin(GL_LINE_LOOP);

    glVertex3f(0.56f, 0.09f, 0.0f);
    glVertex3f(0.56f, -0.06f, 0.0f);
    glVertex3f(0.36f, -0.06f, 0.0f);
    glVertex3f(0.36f, 0.09f, 0.0f);

    glEnd();


    // Center window

    glBegin(GL_LINE_LOOP);

    glVertex3f(0.07f, 0.09f, 0.0f);
    glVertex3f(0.07f, -0.06f, 0.0f);
    glVertex3f(-0.09f, -0.06f, 0.0f);
    glVertex3f(-0.09f, 0.09f, 0.0f);

    glEnd();


    // Left window

    glBegin(GL_LINE_LOOP);

    glVertex3f(-0.37f, 0.09f, 0.0f);
    glVertex3f(-0.37f, -0.06f, 0.0f);
    glVertex3f(-0.57f, -0.06f, 0.0f);
    glVertex3f(-0.57f, 0.09f, 0.0f);

    glEnd();



    glBegin(GL_QUADS);

    glColor3f(0.85f, 0.85f, 0.85f);

    // Right window

    glVertex3f(0.56f, 0.09f, 0.0f);
    glVertex3f(0.56f, -0.06f, 0.0f);
    glVertex3f(0.36f, -0.06f, 0.0f);
    glVertex3f(0.36f, 0.09f, 0.0f);

    // Center window

    glVertex3f(0.07f, 0.09f, 0.0f);
    glVertex3f(0.07f, -0.06f, 0.0f);
    glVertex3f(-0.09f, -0.06f, 0.0f);
    glVertex3f(-0.09f, 0.09f, 0.0f);

    // Left window

    glVertex3f(-0.37f, 0.09f, 0.0f);
    glVertex3f(-0.37f, -0.06f, 0.0f);
    glVertex3f(-0.57f, -0.06f, 0.0f);
    glVertex3f(-0.57f, 0.09f, 0.0f);

    glEnd();


    drawBigPillars(0.0f);
    drawBigPillars(-0.12f);
    drawBigPillars(-0.41f);
    drawBigPillars(-0.53f);



    drawFirstFloorRailings();



    drawGroundFloor();
}



void drawBirds(void)
{
    glColor3f(0.0f, 0.0f, 0.0f);

    glLineWidth(2.0f);


    glBegin(GL_LINE_STRIP);

    glVertex2f(0.45f, 0.78f);
    glVertex2f(0.50f, 0.82f);
    glVertex2f(0.55f, 0.78f);

    glEnd();


    glBegin(GL_LINE_STRIP);

    glVertex2f(0.55f, 0.78f);
    glVertex2f(0.60f, 0.82f);
    glVertex2f(0.65f, 0.78f);

    glEnd();


    glBegin(GL_LINE_STRIP);

    glVertex2f(0.15f, 0.78f);
    glVertex2f(0.20f, 0.82f);
    glVertex2f(0.25f, 0.78f);

    glEnd();


    glBegin(GL_LINE_STRIP);

    glVertex2f(0.25f, 0.78f);
    glVertex2f(0.30f, 0.82f);
    glVertex2f(0.35f, 0.78f);

    glEnd();

    glBegin(GL_LINE_STRIP);

    glVertex2f(-0.65f, 0.67f);
    glVertex2f(-0.60f, 0.70f);
    glVertex2f(-0.55f, 0.67f);

    glEnd();


    glBegin(GL_LINE_STRIP);

    glVertex2f(-0.55f, 0.67f);
    glVertex2f(-0.50f, 0.70f);
    glVertex2f(-0.45f, 0.67f);

    glEnd();
}



void drawAshram(void)
{
    glLoadIdentity();

    glTranslatef(0.0f, 0.0f, -2.3f);

    drawUpperRoof();
    drawFirstFloorRailings();
    drawGroundFloor();
    drawBirds();
}