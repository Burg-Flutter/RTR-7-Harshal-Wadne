#include <stdio.h>
#include <windows.h>
#include <stdlib.h>
#include <math.h>

#include <gl/GL.h>
#include <gl/glu.h>

void drawTent(void)
{
	glTranslatef(-0.5f,0.1f,-1.3f);
	glScalef(0.5f, 0.3f, 0.0f);
	glColor3f(1.0f, 1.0f, 1.0f);

	glBegin(GL_TRIANGLES);
	glVertex3f(-0.27f, 0.11f, 0.0f);
	glVertex3f(0.05f, -0.07f, 0.0f);
	glVertex3f(-0.73f, -0.54f, 0.0f);
	glEnd();

	glBegin(GL_TRIANGLES);
	glVertex3f(0.32f, 0.20f, 0.0f);
	glVertex3f(-0.27f, 0.11f, 0.0f);
	glVertex3f(0.05f, -0.07f, 0.0f);
	glEnd();

	glBegin(GL_TRIANGLES);
	glVertex3f(0.32f, 0.20f, 0.0f);
	glVertex3f(-0.56f, -0.58f, 0.0f);
	glVertex3f(-0.21f, -0.66f, 0.0f);
	glEnd();

	glBegin(GL_TRIANGLES);
	glVertex3f(0.04f, -0.07f, 0.0f);
	glVertex3f(-0.73f, -0.54f, 0.0f);
	glVertex3f(-0.46f, -0.60f, 0.0f);
	glEnd();

	glBegin(GL_TRIANGLES);
	glVertex3f(0.32f, 0.20f, 0.0f);
	glVertex3f(0.56f, -0.58f, 0.0f);
	glVertex3f(0.76f, -0.56f, 0.0f);
	glEnd();

	glBegin(GL_TRIANGLES);
	glVertex3f(0.32f, 0.20f, 0.0f);
	glVertex3f(-0.21f, -0.66f, 0.0f);
	glVertex3f(0.15f, -0.62f, 0.0f);
	glEnd();

	glColor3f(0.50f, 0.35f, 0.20f);
	glBegin(GL_TRIANGLES);
	glVertex3f(0.32f, 0.20f, 0.0f);
	glVertex3f(0.15f, -0.62f, 0.0f);
	glVertex3f(0.56f, -0.58f, 0.0f);
	glEnd();

	glColor3f(0.0f, 0.0f, 0.0f);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	glEnable(GL_LINE_SMOOTH);
	glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);

	glLineWidth(3.0f);
	glBegin(GL_LINE_STRIP);
	glVertex3f(0.32f, 0.20f, 0.0f);
	glVertex3f(-0.27f, 0.11f, 0.0f);
	glVertex3f(-0.73f, -0.54f, 0.0f);
	glVertex3f(-0.21f, -0.66f, 0.0f);
	glVertex3f(0.76f, -0.56f, 0.0f);
	glVertex3f(0.32f, 0.20f, 0.0f);
	glVertex3f(0.56f, -0.58f, 0.0f);
	glVertex3f(0.15f, -0.62f, 0.0f);
	glVertex3f(0.32f, 0.20f, 0.0f);
	glVertex3f(-0.21f, -0.66f, 0.0f);
	glEnd();

	glLineWidth(1.0f);
	glDisable(GL_LINE_SMOOTH);
	glDisable(GL_BLEND);
}