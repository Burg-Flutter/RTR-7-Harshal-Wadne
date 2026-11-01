#include <stdio.h> //for file I/O
#include <windows.h>
#include <stdlib.h>
#include <gl/GL.h>
#include <gl/glu.h>

void RoadOfAashram(void)
{
    glBegin(GL_QUADS);
    glColor3f(0.4f, 0.2f, 0.1f);
    glVertex3f(-5.0f, -1.2f, 0.0f);
    glVertex3f(5.0f, -1.2f, 0.0f);
    glVertex3f(5.0f, -0.8f, 0.0f);
    glVertex3f(-5.0f, -0.8f, 0.0f);
    glEnd();
}