#include <stdio.h>
#include <windows.h>
#include <stdlib.h>
#include <math.h>

#include <gl/GL.h>
#include <gl/glu.h>

void drawPolyTriangle(float x1, float y1,float x2, float y2,float x3, float y3,float r, float g, float b);

void drawLowPolyPolygon(float cx, float cy,float radius, int sides,float r, float g, float b);

void drawTreeTrunk(void)
{
    glColor3f(0.35f, 0.20f, 0.10f);

    glBegin(GL_QUADS);
    glVertex2f(-0.15f, -0.7f);
    glVertex2f(0.15f, -0.7f);
    glVertex2f(0.05f, 0.0f);
    glVertex2f(-0.05f, 0.0f);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2f(-0.05f, -0.1f);
    glVertex2f(0.0f, -0.1f);
    glVertex2f(-0.3f, 0.3f);
    glVertex2f(-0.4f, 0.2f);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2f(0.0f, -0.1f);
    glVertex2f(0.05f, -0.1f);
    glVertex2f(0.4f, 0.2f);
    glVertex2f(0.3f, 0.3f);
    glEnd();

    glBegin(GL_TRIANGLES);
    glVertex2f(-0.04f, 0.0f);
    glVertex2f(0.04f, 0.0f);
    glVertex2f(0.0f, 0.4f);
    glEnd();
}

void drawTreeCanopy(void)
{
    drawLowPolyPolygon(-0.35f, 0.35f, 0.25f, 8, 0.15f, 0.40f, 0.20f);
    drawLowPolyPolygon(-0.15f, 0.45f, 0.20f, 7, 0.20f, 0.45f, 0.25f);
    drawLowPolyPolygon(-0.45f, 0.15f, 0.18f, 6, 0.10f, 0.35f, 0.15f);
    drawLowPolyPolygon(-0.55f, 0.25f, 0.15f, 7, 0.25f, 0.50f, 0.30f);
    drawLowPolyPolygon(-0.25f, 0.55f, 0.18f, 8, 0.18f, 0.42f, 0.22f);

    drawLowPolyPolygon(0.35f, 0.35f, 0.25f, 8, 0.85f, 0.45f, 0.10f);
    drawLowPolyPolygon(0.15f, 0.45f, 0.20f, 7, 0.90f, 0.60f, 0.15f);
    drawLowPolyPolygon(0.45f, 0.15f, 0.18f, 6, 0.80f, 0.35f, 0.10f);
    drawLowPolyPolygon(0.55f, 0.25f, 0.15f, 7, 0.95f, 0.75f, 0.20f);
    drawLowPolyPolygon(0.25f, 0.55f, 0.18f, 8, 0.90f, 0.50f, 0.12f);

    drawLowPolyPolygon(-0.08f, 0.60f, 0.18f, 7, 0.20f, 0.45f, 0.25f);
    drawLowPolyPolygon(0.08f, 0.60f, 0.18f, 7, 0.90f, 0.60f, 0.15f);
}

void drawPolyTriangle(float x1, float y1, float x2, float y2, float x3, float y3, float r, float g, float b)
{
    glColor3f(r, g, b);
    glBegin(GL_TRIANGLES);
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glVertex2f(x3, y3);
    glEnd();
}

void drawLowPolyPolygon(float cx, float cy, float radius, int sides, float r, float g, float b)
{
    glColor3f(r, g, b);
    glBegin(GL_POLYGON);

    float angle_step = 360.0f / sides;

    for (int i = 0; i < sides; i++)
    {
        float theta = i * angle_step * 3.14159f / 180.0f;
        float x = cx + radius * cos(theta);
        float y = cy + radius * sin(theta);

        glVertex2f(x, y);
    }
    glEnd();
}

void drawTree(void)
{
    glTranslatef(1.0f, 0.0f, 0.0f);
    glTranslatef(0.0f, 0.0f, -3.5f);
    drawTreeTrunk();
    drawTreeCanopy();
}