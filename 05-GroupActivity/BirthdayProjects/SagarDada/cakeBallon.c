#include <stdio.h>
#include <windows.h>
#include <stdlib.h>
#include <math.h>

#include <gl/GL.h>
#include <gl/glu.h>
void renderCake(void)
{
    // base layer
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(-0.15f, 0.0f);
    glVertex2f(0.15f, 0.0f);
    glVertex2f(0.15f, -0.3f);
    glVertex2f(-0.15f, -0.3f);
    glEnd();

    // base top circle
    glColor3f(0.05f, 1.0f, 1.0f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0.0f, 0.0f);
    for (int i = 0; i <= 360; i++)
    {
        float angle = i * 3.14159f / 180.0f;
        glVertex2f(cos(angle) * 0.15f, sin(angle) * 0.05f);
    }
    glEnd();

    // base bottom circle
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0.0f, -0.3f);
    for (int i = 0; i <= 360; i++)
    {
        float angle = i * 3.14159f / 180.0f;
        glVertex2f(cos(angle) * 0.15f, -0.3f + sin(angle) * 0.05f);
    }
    glEnd();

    // second layer bottom circle
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0.0f, 0.0f);
    for (int i = 0; i <= 360; i++)
    {
        float angle = i * 3.14159f / 180.0f;
        glVertex2f(cos(angle) * 0.1005f, sin(angle) * 0.0335f);
    }
    glEnd();

    // second layer
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(-0.1f, 0.0f);
    glVertex2f(0.1f, 0.0f);
    glVertex2f(0.1f, 0.2f);
    glVertex2f(-0.1f, 0.2f);
    glEnd();

    // second layer top circle
    glColor3f(0.05f, 1.0f, 1.0f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0.0f, 0.2f);
    for (int i = 0; i <= 360; i++)
    {
        float angle = i * 3.14159f / 180.0f;
        glVertex2f(cos(angle) * 0.1005f, 0.2f + sin(angle) * 0.0335f);
    }
    glEnd();

    // top layer bottom circle
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0.0f, 0.2f);
    for (int i = 0; i <= 360; i++)
    {
        float angle = i * 3.14159f / 180.0f;
        glVertex2f(cos(angle) * 0.063f, 0.2f + sin(angle) * 0.021f);
    }
    glEnd();

    // top layer
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(-0.063f, 0.2f);
    glVertex2f(0.063f, 0.2f);
    glVertex2f(0.063f, 0.35f);
    glVertex2f(-0.063f, 0.35f);
    glEnd();

    // top ellipsis
    glColor3f(0.05f, 1.0f, 1.0f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0.0f, 0.35f);
    for (int i = 0; i <= 360; i++)
    {
        float angle = i * 3.14159f / 180.0f;
        glVertex2f(cos(angle) * 0.063f, 0.35f + sin(angle) * 0.021f);
    }
    glEnd();
}

void renderCandle(void)
{
    // candle flame
    glColor3f(1.0f, 1.0f, 0.0f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0.01f, 0.0f);
    for (int i = 0; i <= 360; i++)
    {
        float angle = i * 3.14159f / 180.0f;
        glVertex2f(0.01f + cos(angle) * 0.005f, sin(angle) * 0.04f);
    }
    glEnd();

    // candle body
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(0.02f, 0.0f);
    glVertex2f(0.02f, -0.15f);
    glVertex2f(0.0f, -0.15f);
    glEnd();
}

void renderBalloon(void)
{
    // string
    glColor3f(1.0f, 1.0f, 1.0f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    glVertex2f(0.0f, -0.75f);
    glVertex2f(0.0f, -1.30f);
    glEnd();
    glLineWidth(1.0f);

    // balloon (defaulted to red - use glColor3f before calling if needed, though Triangle_Fan overrides it)
    glColor3f(0.9f, 0.1f, 0.3f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0.0f, 0.0f);
    for (int i = 0; i <= 360; i++)
    {
        float angle = i * 3.14159265f / 180.0f;
        glVertex2f(cosf(angle) * 0.30f, sinf(angle) * 0.75f);
    }
    glEnd();
}

void renderPerson(void)
{
    // face
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0.06f, 0.2f);
    for (int i = 0; i <= 361; i++)
    {
        float angle = i * 3.14159f / 180.0f;
        glVertex2f(0.06f + (cos(angle) * 0.1f), 0.2f + (sin(angle) * 0.17f));
    }
    glEnd();

    // left eye
    glColor3f(0.1f, 0.1f, 0.1f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0.02f, 0.25f);
    for (int i = 0; i <= 361; i++)
    {
        float angle = i * 3.14159f / 180.0f;
        glVertex2f(0.02f + (cos(angle) * 0.01f), 0.25f + (sin(angle) * 0.017f));
    }
    glEnd();

    // right eye
    glColor3f(0.1f, 0.1f, 0.1f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0.1f, 0.25f);
    for (int i = 0; i <= 361; i++)
    {
        float angle = i * 3.14159f / 180.0f;
        glVertex2f(0.1f + (cos(angle) * 0.01f), 0.25f + (sin(angle) * 0.017f));
    }
    glEnd();

    // mouth
    glColor3f(0.1f, 0.1f, 0.1f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0.06f, 0.15f);
    for (int i = 180; i <= 361; i++)
    {
        float angle = i * 3.14159f / 180.0f;
        glVertex2f(0.06f + (cos(angle) * 0.03f), 0.15f + (sin(angle) * 0.051f));
    }
    glEnd();

    // hand right
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(0.2f, 0.0f);
    glVertex2f(0.2f, -0.15f);
    glVertex2f(0.27f, -0.25f);
    glVertex2f(0.35f, -0.25f);
    glVertex2f(0.27f, -0.25f);
    glVertex2f(0.35f, -0.25f);
    glVertex2f(0.15f, -0.47f);
    glVertex2f(0.07f, -0.45f);
    glEnd();

    // shirt
    glColor3f(0.228f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(-0.075f, 0.0f);
    glVertex2f(0.2f, 0.0f);
    glVertex2f(0.205f, -0.6f);
    glVertex2f(-0.080f, -0.6f);
    glEnd();

    // hand left
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(-0.075f, 0.0f);
    glVertex2f(-0.075f, -0.15f);
    glVertex2f(-0.15f, -0.25f);
    glVertex2f(-0.24f, -0.25f);
    glVertex2f(-0.15f, -0.25f);
    glVertex2f(-0.24f, -0.25f);
    glVertex2f(-0.075f, -0.45f);
    glVertex2f(-0.075f, -0.35f);
    glEnd();

    // leg1
    glColor3f(0.255f, 0.253f, 0.208f);
    glBegin(GL_QUADS);
    glVertex2f(0.05f, -0.6f);
    glVertex2f(-0.075f, -0.6f);
    glVertex2f(-0.075f, -1.0f);
    glVertex2f(0.0f, -1.0f);
    glEnd();

    // leg2
    glBegin(GL_QUADS);
    glVertex2f(0.075f, -0.6f);
    glVertex2f(0.2f, -0.6f);
    glVertex2f(0.2f, -1.0f);
    glVertex2f(0.125f, -1.0f);
    glEnd();

    // shoe1
    glColor3f(0.1f, 0.1f, 0.1f);
    glBegin(GL_QUADS);
    glVertex2f(0.0f, -1.0f);
    glVertex2f(-0.075f, -1.0f);
    glVertex2f(-0.135f, -1.1f);
    glVertex2f(0.0f, -1.1f);
    glEnd();

    // shoe2
    glBegin(GL_QUADS);
    glVertex2f(0.125f, -1.0f);
    glVertex2f(0.2f, -1.0f);
    glVertex2f(0.25f, -1.1f);
    glVertex2f(0.125f, -1.1f);
    glEnd();
}