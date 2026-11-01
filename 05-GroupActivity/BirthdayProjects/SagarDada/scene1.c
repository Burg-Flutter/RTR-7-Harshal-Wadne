
#include <stdio.h>
#include <windows.h>
#include <stdlib.h>
#include <math.h>

#include <gl/GL.h>
#include <gl/glu.h>
void EveningBackground(void)
{

	glTranslatef(0.0f, 0.0f, 1.5f);
	glBegin(GL_QUADS);

	// Top
	glColor3f(0.05f, 0.02f, 0.15f);
	glVertex3f(-2.0f, 2.0f, -4.0f);
	glVertex3f(2.0f, 2.0f, -4.0f);

	// Bottom
	glColor3f(0.95f, 0.35f, 0.10f);
	glVertex3f(2.0f, -1.5f, -4.0f);
	glVertex3f(-2.0f, -1.5f, -4.0f);

	glEnd();
}