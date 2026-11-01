#include <stdio.h>
#include <windows.h>
#include <stdlib.h>
#include <math.h>

#include <gl/GL.h>
#include <gl/glu.h>

void drawCircle(float cx, float cy, float radius, float r, float g, float b)
{
    glColor3f(r, g, b);
    glBegin(GL_POLYGON);
    for (int i = 0; i < 20; i++)
    {
        float theta = i * 3.14159f * 2.0f / 20.0f;
        glVertex2f(cx + radius * cos(theta), cy + radius * sin(theta));
    }
    glEnd();
}

void drawStem(float x1, float y1, float x2, float y2)
{
    glColor3f(0.2f, 0.6f, 0.2f); 
    glLineWidth(4.0f);
    glBegin(GL_LINES);
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glEnd();
    glLineWidth(1.0f);
}

void drawSimpleFlower(float cx, float cy, float size, float pr, float pg, float pb)
{
    drawCircle(cx - size, cy, size, pr, pg, pb); 
    drawCircle(cx + size, cy, size, pr, pg, pb); 
    drawCircle(cx, cy - size, size, pr, pg, pb); 
    drawCircle(cx, cy + size, size, pr, pg, pb); 

    drawCircle(cx, cy, size * 0.6f, 0.9f, 0.8f, 0.2f);
}


void drawFlowerBed(void)
{
    glTranslatef(0.5f, 2.5f, 0.0f);
    glScalef(0.3f, 0.4f, 0.0f);
    drawStem(-0.25f, -1.0f, -0.25f, -0.4f); 
    drawStem(0.00f, -1.0f, 0.00f, -0.2f); 
    drawStem(0.25f, -1.0f, 0.25f, -0.5f); 

    drawSimpleFlower(-0.25f, -0.4f, 0.1f, 0.9f, 0.3f, 0.3f);
    drawSimpleFlower(0.00f, -0.2f, 0.12f, 0.3f, 0.5f, 0.9f);
    drawSimpleFlower(0.25f, -0.5f, 0.08f, 0.9f, 0.5f, 0.8f);
}