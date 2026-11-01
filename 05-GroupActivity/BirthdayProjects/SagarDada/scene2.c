#include <stdio.h>
#include <windows.h>
#include <stdlib.h>
#include <math.h>

#include <gl/GL.h>
#include <gl/glu.h>

void drawGroundRidges(void)
{
	// ---------------- BACK RIDGE ----------------
	glBegin(GL_POLYGON);

	glColor3f(0.55f, 0.72f, 0.25f);

	// All Y-coordinates increased by +0.45f to push the ridge up
	glVertex3f(-2.0f, 0.40f, -3.90f);
	glVertex3f(-1.60f, 0.55f, -3.90f);
	glVertex3f(-1.20f, 0.63f, -3.90f);
	glVertex3f(-0.80f, 0.57f, -3.90f);
	glVertex3f(-0.40f, 0.47f, -3.90f);
	glVertex3f(0.00f, 0.55f, -3.90f);
	glVertex3f(0.45f, 0.65f, -3.90f);
	glVertex3f(0.90f, 0.57f, -3.90f);
	glVertex3f(1.30f, 0.50f, -3.90f);
	glVertex3f(1.70f, 0.57f, -3.90f);
	glVertex3f(2.0f, 0.45f, -3.90f);

	// Base of the ridge
	glVertex3f(2.0f, -0.05f, -3.90f);
	glVertex3f(-2.0f, -0.05f, -3.90f);

	glEnd();

	// ---------------- FRONT RIDGE ----------------
	glBegin(GL_POLYGON);

	glColor3f(0.45f, 0.68f, 0.20f);

	// All Y-coordinates increased by +0.45f
	glVertex3f(-2.0f, 0.20f, -3.85f);
	glVertex3f(-1.60f, 0.40f, -3.85f);
	glVertex3f(-1.20f, 0.47f, -3.85f);
	glVertex3f(-0.80f, 0.37f, -3.85f);
	glVertex3f(-0.40f, 0.25f, -3.85f);
	glVertex3f(0.00f, 0.35f, -3.85f);
	glVertex3f(0.45f, 0.45f, -3.85f);
	glVertex3f(0.90f, 0.40f, -3.85f);
	glVertex3f(1.30f, 0.30f, -3.85f);
	glVertex3f(1.70f, 0.37f, -3.85f);
	glVertex3f(2.0f, 0.25f, -3.85f);

	// Base of the ridge
	glVertex3f(2.0f, -0.25f, -3.85f);
	glVertex3f(-2.0f, -0.25f, -3.85f);

	glEnd();
}

void MorningBackgroud(void)
{
	glTranslatef(0.0f, 0.0f, 1.5f);

	// ---------------- SKY ----------------
	glBegin(GL_QUADS);

	glColor3f(0.20f, 0.65f, 0.95f);
	glVertex3f(-2.0f, 1.5f, -4.0f);

	glColor3f(0.15f, 0.70f, 0.95f);
	glVertex3f(2.0f, 1.5f, -4.0f);

	// Shifted UP to 0.40f to perfectly hide behind the new taller ridges
	glColor3f(0.55f, 0.90f, 0.95f);
	glVertex3f(2.0f, 0.40f, -4.0f);

	glColor3f(0.60f, 0.92f, 0.96f);
	glVertex3f(-2.0f, 0.40f, -4.0f);

	glEnd();


	// ---------------- RIDGES ----------------
	drawGroundRidges();


	// ---------------- FOREGROUND GROUND ----------------
	glBegin(GL_QUADS);

	// Shifted UP to 0.30f to overlap the bottom of the ridges seamlessly
	glColor3f(0.55f, 0.78f, 0.05f);
	glVertex3f(-2.0f, 0.30f, -3.80f);

	glColor3f(0.60f, 0.80f, 0.06f);
	glVertex3f(2.0f, 0.30f, -3.80f);

	// Bottom remains anchored at the bottom of the screen
	glColor3f(0.40f, 0.65f, 0.02f);
	glVertex3f(2.0f, -1.0f, -3.80f);

	glColor3f(0.45f, 0.68f, 0.02f);
	glVertex3f(-2.0f, -1.0f, -3.80f);

	glEnd();
}