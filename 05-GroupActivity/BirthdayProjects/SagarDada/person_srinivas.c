#include <stdio.h> //for file I/O
#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include <gl/GL.h>
#include <gl/glu.h>


void suj_drawPersonWithFlower(void)
{

	//Variable declarations
	int suj_i;
	float suj_Angle;
	float suj_x;
	float suj_y;

	//Face
	glBegin(GL_TRIANGLE_FAN);
	glColor3f(0.97f, 0.83f, 0.65f);
	glVertex3f(0.0f, 0.45f, 0.0f);

	for (suj_i = 0; suj_i <= 720; suj_i += 10)
	{
		suj_Angle = suj_i * 3.14159265f / 360.0f;
		suj_x = 0.1f * cos(suj_Angle);
		suj_y = 0.1f * sin(suj_Angle) + 0.45f;

		glVertex3f(suj_x, suj_y, 0.0f);
	}

	glEnd();

	//Left Eye
	glBegin(GL_QUADS);
	glColor3f(0.0f, 0.0f, 0.0f);
	glVertex3f(-0.055f, 0.475f, 0.0f);
	glVertex3f(-0.035f, 0.475f, 0.0f);
	glVertex3f(-0.035f, 0.445f, 0.0f);
	glVertex3f(-0.055f, 0.445f, 0.0f);
	glEnd();

	//Right Eye
	glBegin(GL_QUADS);
	glColor3f(0.0f, 0.0f, 0.0f);
	glVertex3f(0.035f, 0.475f, 0.0f);
	glVertex3f(0.055f, 0.475f, 0.0f);
	glVertex3f(0.055f, 0.445f, 0.0f);
	glVertex3f(0.035f, 0.445f, 0.0f);
	glEnd();

	//Upper Body
	glBegin(GL_QUADS);
	glColor3f(0.294f, 0.588f, 0.573f);
	glVertex3f(-0.12f, 0.35f, 0.0f);
	glVertex3f(0.13f, 0.35f, 0.0f);
	glVertex3f(0.13f, -0.1f, 0.0f);
	glVertex3f(-0.12f, -0.1f, 0.0f);
	glEnd();

	//Left Hand
	glBegin(GL_QUADS);
	glColor3f(0.294f, 0.588f, 0.573f);
	glVertex3f(-0.12f, 0.35f, 0.0f);
	glVertex3f(-0.04f, 0.32f, 0.0f);
	glVertex3f(-0.17f, 0.0f, 0.0f);
	glVertex3f(-0.23f, 0.0f, 0.0f);
	glEnd();


	//Right Hand
	glBegin(GL_QUADS);
	glColor3f(0.294f, 0.588f, 0.573f);
	glVertex3f(0.13f, 0.35f, 0.0f);
	glVertex3f(0.04f, 0.32f, 0.0f);
	glVertex3f(0.2f, 0.12f, 0.0f);
	glVertex3f(0.26f, 0.14f, 0.0f);
	glEnd();

	glBegin(GL_QUADS);
	glColor3f(0.294f, 0.588f, 0.573f);
	glVertex3f(0.20f, 0.12f, 0.0f);
	glVertex3f(0.26f, 0.14f, 0.0f);
	glVertex3f(0.16f, 0.02f, 0.0f);
	glVertex3f(0.10f, 0.00f, 0.0f);
	glEnd();

	//Left Leg
	glBegin(GL_QUADS);
	glColor3f(0.294f, 0.588f, 0.573f);
	glVertex3f(-0.1f, -0.1f, 0.0f);
	glVertex3f(-0.0f, -0.1f, 0.0f);
	glVertex3f(-0.02f, -0.5f, 0.0f);
	glVertex3f(-0.1f, -0.5f, 0.0f);
	glEnd();

	glBegin(GL_QUADS);
	glColor3f(0.294f, 0.588f, 0.573f);
	glVertex3f(-0.13f, -0.55f, 0.0f);
	glVertex3f(-0.02f, -0.55f, 0.0f);
	glVertex3f(-0.02f, -0.50f, 0.0f);
	glVertex3f(-0.10f, -0.50f, 0.0f);
	glEnd();

	//Right Leg
	glBegin(GL_QUADS);
	glColor3f(0.294f, 0.588f, 0.573f);
	glVertex3f(0.0f, -0.1f, 0.0f);
	glVertex3f(0.11f, -0.1f, 0.0f);
	glVertex3f(0.11f, -0.5f, 0.0f);
	glVertex3f(0.03f, -0.5f, 0.0f);
	glEnd();

	glBegin(GL_QUADS);
	glColor3f(0.294f, 0.588f, 0.573f);
	glVertex3f(0.14f, -0.55f, 0.0f);
	glVertex3f(0.03f, -0.55f, 0.0f);
	glVertex3f(0.03f, -0.50f, 0.0f);
	glVertex3f(0.11f, -0.50f, 0.0f);
	glEnd();

}