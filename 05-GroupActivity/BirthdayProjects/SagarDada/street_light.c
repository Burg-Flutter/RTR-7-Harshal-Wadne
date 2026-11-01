#include <stdio.h>
#include <windows.h>
#include <stdlib.h>
#include <gl/GL.h>
#include <gl/glu.h>

void drawStreetLight(void)
{
	glBegin(GL_QUADS);
	glColor3f(0.12f, 0.12f, 0.14f);
	glVertex2f(-0.015f, 1.0f);
	glVertex2f(0.015f, 1.0f);
	glVertex2f(0.015f, 0.0f);
	glVertex2f(-0.015f, 0.0f);

	glVertex2f(-0.015f, 1.0f);
	glVertex2f(0.17f, 1.0f);
	glVertex2f(0.17f, 0.98f);
	glVertex2f(-0.015f, 0.98f);

	glVertex2f(0.12f, 0.98f);
	glVertex2f(0.22f, 0.98f);
	glVertex2f(0.20f, 0.94f);
	glVertex2f(0.14f, 0.94f);
	glEnd();

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	glBegin(GL_TRIANGLES);
	glColor4f(1.0f, 0.92f, 0.25f, 0.95f);
	glVertex2f(0.17f, 0.94f);
	glColor4f(1.0f, 0.92f, 0.25f, 0.0f);
	glVertex2f(0.02f, 0.78f);
	glVertex2f(0.32f, 0.78f);
	glEnd();

	glDisable(GL_BLEND);
}
