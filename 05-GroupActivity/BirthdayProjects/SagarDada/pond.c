#include <stdio.h>
#include <windows.h>
#include <stdlib.h>
#include <math.h>

#include <gl/GL.h>
#include <gl/glu.h>


void drawPond(void)
{
    
    glTranslatef(-0.6f, -0.4f, -3.0f);
    glScalef(0.5f, 0.3f, 1.0f);
    glBegin(GL_QUADS);
    glColor3f(0.33f, 0.52f, 0.68f); // Dark
    glVertex2f(-0.99f, 0.4f);
    glVertex2f(-0.6f, 0.6f);
    glVertex2f(-0.55f, 0.45f);
    glVertex2f(-0.99f, 0.3f);
    glEnd();

    // b
    glBegin(GL_QUADS);
    glColor3f(0.64f, 0.77f, 0.85f); // Medium
    glVertex2f(-0.6f, 0.6f);
    glVertex2f(-0.2f, 0.4f);
    glVertex2f(-0.5f, 0.4f);
    glVertex2f(-0.55f, 0.45f);
    glEnd();

    // c
    glBegin(GL_TRIANGLES);
    glColor3f(0.68f, 0.8f, 0.85f); // Light
    glVertex2f(-0.99f, 0.3f);
    glVertex2f(-0.55f, 0.45f);
    glVertex2f(-0.5f, 0.4f);
    glEnd();

    // d
    glBegin(GL_QUADS);
    glColor3f(0.68f, 0.8f, 0.85f); // Light
    glVertex2f(-0.99f, 0.3f);
    glVertex2f(-0.5f, 0.4f);
    glVertex2f(0.0f, 0.4f);
    glVertex2f(-0.99f, 0.2f);
    glEnd();

    // e
    glBegin(GL_TRIANGLES);
    glColor3f(0.64f, 0.77f, 0.85f); // Medium
    glVertex2f(-0.2f, 0.4f);
    glVertex2f(0.35f, 0.5f);
    glVertex2f(0.4f, 0.4f);
    glEnd();

    // f
    glBegin(GL_QUADS);
    glColor3f(0.68f, 0.8f, 0.85f); // Light
    glVertex2f(0.0f, 0.4f);
    glVertex2f(0.4f, 0.4f);
    glVertex2f(0.7f, 0.3f);
    glVertex2f(0.30f, 0.15f);
    glEnd();

    // g
    glBegin(GL_TRIANGLES);
    glColor3f(0.33f, 0.52f, 0.68f); // Dark
    glVertex2f(0.35f, 0.5f);
    glVertex2f(0.7f, 0.3f);
    glVertex2f(0.4f, 0.4f);
    glEnd();

    // h
    glBegin(GL_TRIANGLES);
    glColor3f(0.64f, 0.77f, 0.85f); // Medium
    glVertex2f(0.45f, 0.22f);
    glVertex2f(0.7f, 0.3f);
    glVertex2f(0.9f, 0.0f);
    glEnd();

    // i
    glBegin(GL_QUADS);
    glColor3f(0.64f, 0.77f, 0.85f); // Medium
    glVertex2f(-0.99f, 0.2f);
    glVertex2f(0.0f, 0.4f);
    glVertex2f(0.5f, -0.02f);
    glVertex2f(-0.99f, -0.07f);
    glEnd();

    // j
    glBegin(GL_TRIANGLES);
    glColor3f(0.33f, 0.52f, 0.68f); // Dark
    glVertex2f(-0.55f, -0.15f);
    glVertex2f(0.6f, -0.15f);
    glVertex2f(0.45f, -0.2f);
    glEnd();

    // k
    glBegin(GL_TRIANGLES);
    glColor3f(0.64f, 0.77f, 0.85f); // Medium
    glVertex2f(-0.55f, -0.15f);
    glVertex2f(0.45f, -0.2f);
    glVertex2f(0.0f, -0.4f);
    glEnd();

    // l
    glBegin(GL_TRIANGLES);
    glColor3f(0.68f, 0.8f, 0.85f); // Light
    glVertex2f(0.0f, -0.4f);
    glVertex2f(0.9f, 0.0f);
    glVertex2f(0.3f, -0.5f);
    glEnd();

    // m
    glBegin(GL_QUADS);
    glColor3f(0.64f, 0.77f, 0.85f); // Medium
    glVertex2f(-0.95f, -0.35f);
    glVertex2f(-0.2f, -0.3f);
    glVertex2f(0.15f, -0.45f);
    glVertex2f(-0.1f, -0.5f);
    glEnd();

    // n
    glBegin(GL_TRIANGLES);
    glColor3f(0.33f, 0.52f, 0.68f); // Dark
    glVertex2f(-0.95f, -0.35f);
    glVertex2f(-0.55f, -0.15f);
    glVertex2f(-0.2f, -0.3f);
    glEnd();

    // o
    glBegin(GL_TRIANGLES);
    glColor3f(0.33f, 0.52f, 0.68f); // Dark
    glVertex2f(-0.99f, -0.25f);
    glVertex2f(-0.55f, -0.15f);
    glVertex2f(-0.95f, -0.35f);
    glEnd();

    // p
    glBegin(GL_POLYGON);
    glColor3f(0.68f, 0.8f, 0.85f); // Light
    glVertex2f(-0.99f, -0.05f);
    glVertex2f(0.9f, 0.0f);
    glVertex2f(0.6f, -0.15f);
    glVertex2f(-0.55f, -0.15f);
    glVertex2f(-0.99f, -0.25f);
    glEnd();

    // q
    glBegin(GL_QUADS);
    glColor3f(0.64f, 0.77f, 0.85f); // Medium
    glVertex2f(0.30f, 0.15f);
    glVertex2f(0.5f, 0.23f);
    glVertex2f(0.9f, 0.0f);
    glVertex2f(0.5f, -0.02f);
    glEnd();

    // r
    glBegin(GL_TRIANGLES);
    glColor3f(0.33f, 0.52f, 0.68f); // Dark
    glVertex2f(-0.6f, 0.15f);
    glVertex2f(0.0f, 0.15f);
    glVertex2f(0.0f, 0.10f);
    glEnd();
}