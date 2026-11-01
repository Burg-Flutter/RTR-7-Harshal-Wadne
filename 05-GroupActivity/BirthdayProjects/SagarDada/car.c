#include <stdio.h>
#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include <gl/GL.h>
#include <gl/glu.h>

void renderCar(void)
{
    const float PI = 3.14159265f;
    int i;
    float theta;

    glColor3f(0.0f, 0.0f, 0.7f);
    glBegin(GL_POLYGON);
    glVertex2f(-0.8f, -0.1f);
    glVertex2f(0.8f, -0.1f);
    glVertex2f(0.8f, 0.0f);
    glVertex2f(0.4f, 0.15f);
    glVertex2f(-0.8f, 0.15f);
    glVertex2f(-0.8f, 0.0f);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(-0.7f, 0.15f);
    glVertex2f(0.3f, 0.15f);
    glVertex2f(0.0f, 0.45f);
    glVertex2f(-0.4f, 0.45f);
    glEnd();

    glColor3f(0.25f, 0.25f, 0.25f);

    glBegin(GL_POLYGON);
    glVertex2f(-0.65f, 0.17f);
    glVertex2f(-0.17f, 0.17f);
    glVertex2f(-0.17f, 0.42f);
    glVertex2f(-0.38f, 0.42f);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(-0.13f, 0.17f);
    glVertex2f(0.25f, 0.17f);
    glVertex2f(0.0f, 0.42f);
    glVertex2f(-0.13f, 0.42f);
    glEnd();

    glColor3f(0.1f, 0.1f, 0.1f);

    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(-0.4f, -0.17f);
    for (i = 0; i <= 360; i += 15)
    {
        theta = i * PI / 180.0f;
        glVertex2f(-0.4f + 0.07f * cos(theta),
            -0.17f + 0.07f * sin(theta));
    }
    glEnd();

    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0.4f, -0.17f);
    for (i = 0; i <= 360; i += 15)
    {
        theta = i * PI / 180.0f;
        glVertex2f(0.4f + 0.07f * cos(theta),
            -0.17f + 0.07f * sin(theta));
    }
    glEnd();
}