#include <stdio.h>
#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include <gl/GL.h>
#include <gl/glu.h>

void boyEllipse(float cx, float cy, float rx, float ry, float r, float g, float b)
{
	int i;
	float angle;

	glColor3f(r, g, b);
	glBegin(GL_TRIANGLE_FAN);
	glVertex2f(cx, cy);
	for (i = 0; i <= 360; i += 10)
	{
		angle = i * 3.14159265f / 180.0f;
		glVertex2f(cx + rx * cos(angle), cy + ry * sin(angle));
	}
	glEnd();
}

void drawBirthdayBoy(void)
{
	int i;
	float angle;

	glBegin(GL_QUADS);
	glColor3f(1.0f, 0.62f, 0.12f);
	glVertex2f(-0.21f, 1.12f);
	glVertex2f(-0.27f, 1.07f);
	glColor3f(0.95f, 0.45f, 0.20f);
	glVertex2f(-0.37f, 0.82f);
	glVertex2f(-0.30f, 0.78f);

	glColor3f(1.0f, 0.62f, 0.12f);
	glVertex2f(0.21f, 1.12f);
	glVertex2f(0.27f, 1.07f);
	glColor3f(0.95f, 0.45f, 0.20f);
	glVertex2f(0.37f, 0.82f);
	glVertex2f(0.30f, 0.78f);
	glEnd();

	boyEllipse(-0.345f, 0.75f, 0.045f, 0.045f, 0.97f, 0.83f, 0.65f);
	boyEllipse(0.345f, 0.75f, 0.045f, 0.045f, 0.97f, 0.83f, 0.65f);

	glBegin(GL_QUADS);
	glColor3f(0.22f, 0.30f, 0.65f);
	glVertex2f(-0.19f, 0.65f);
	glVertex2f(-0.01f, 0.65f);
	glColor3f(0.10f, 0.14f, 0.36f);
	glVertex2f(-0.02f, 0.08f);
	glVertex2f(-0.17f, 0.08f);

	glColor3f(0.22f, 0.30f, 0.65f);
	glVertex2f(0.01f, 0.65f);
	glVertex2f(0.19f, 0.65f);
	glColor3f(0.10f, 0.14f, 0.36f);
	glVertex2f(0.17f, 0.08f);
	glVertex2f(0.02f, 0.08f);

	glColor3f(0.22f, 0.30f, 0.65f);
	glVertex2f(-0.19f, 0.65f);
	glVertex2f(0.19f, 0.65f);
	glColor3f(0.18f, 0.25f, 0.55f);
	glVertex2f(0.19f, 0.50f);
	glVertex2f(-0.19f, 0.50f);
	glEnd();

	glBegin(GL_QUADS);
	glColor3f(0.25f, 0.12f, 0.06f);
	glVertex2f(-0.21f, 0.0f);
	glVertex2f(-0.01f, 0.0f);
	glVertex2f(-0.02f, 0.08f);
	glVertex2f(-0.17f, 0.08f);

	glVertex2f(0.01f, 0.0f);
	glVertex2f(0.21f, 0.0f);
	glVertex2f(0.17f, 0.08f);
	glVertex2f(0.02f, 0.08f);
	glEnd();

	glBegin(GL_QUADS);
	glColor3f(1.0f, 0.62f, 0.12f);
	glVertex2f(-0.21f, 1.12f);
	glVertex2f(0.21f, 1.12f);
	glColor3f(0.88f, 0.12f, 0.36f);
	glVertex2f(0.19f, 0.62f);
	glVertex2f(-0.19f, 0.62f);
	glEnd();

	glBegin(GL_QUADS);
	glColor3f(0.30f, 0.17f, 0.08f);
	glVertex2f(-0.19f, 0.65f);
	glVertex2f(0.19f, 0.65f);
	glVertex2f(0.19f, 0.60f);
	glVertex2f(-0.19f, 0.60f);

	glColor3f(0.95f, 0.80f, 0.20f);
	glVertex2f(-0.03f, 0.645f);
	glVertex2f(0.03f, 0.645f);
	glVertex2f(0.03f, 0.605f);
	glVertex2f(-0.03f, 0.605f);
	glEnd();

	boyEllipse(0.0f, 0.95f, 0.013f, 0.013f, 1.0f, 1.0f, 1.0f);
	boyEllipse(0.0f, 0.85f, 0.013f, 0.013f, 1.0f, 1.0f, 1.0f);
	boyEllipse(0.0f, 0.75f, 0.013f, 0.013f, 1.0f, 1.0f, 1.0f);

	glBegin(GL_QUADS);
	glColor3f(0.90f, 0.74f, 0.56f);
	glVertex2f(-0.045f, 1.17f);
	glVertex2f(0.045f, 1.17f);
	glVertex2f(0.045f, 1.10f);
	glVertex2f(-0.045f, 1.10f);
	glEnd();

	glBegin(GL_TRIANGLES);
	glColor3f(0.90f, 0.74f, 0.56f);
	glVertex2f(-0.06f, 1.12f);
	glVertex2f(0.06f, 1.12f);
	glVertex2f(0.0f, 1.03f);
	glEnd();

	boyEllipse(0.0f, 1.32f, 0.145f, 0.165f, 0.97f, 0.83f, 0.65f);

	boyEllipse(-0.055f, 1.335f, 0.018f, 0.026f, 0.1f, 0.1f, 0.1f);
	boyEllipse(0.055f, 1.335f, 0.018f, 0.026f, 0.1f, 0.1f, 0.1f);

	glColor3f(0.55f, 0.08f, 0.10f);
	glBegin(GL_TRIANGLE_FAN);
	glVertex2f(0.0f, 1.265f);
	for (i = 180; i <= 360; i += 10)
	{
		angle = i * 3.14159265f / 180.0f;
		glVertex2f(0.055f * cos(angle), 1.265f + 0.04f * sin(angle));
	}
	glEnd();

	glBegin(GL_QUADS);
	glColor3f(0.85f, 0.10f, 0.55f);
	glVertex2f(-0.15f, 1.43f);
	glVertex2f(0.15f, 1.43f);
	glColor3f(0.85f, 0.10f, 0.55f);
	glVertex2f(0.1372f, 1.47f);
	glVertex2f(-0.1372f, 1.47f);
	glEnd();

	glBegin(GL_TRIANGLES);
	glColor3f(0.85f, 0.10f, 0.55f);
	glVertex2f(-0.1372f, 1.47f);
	glVertex2f(0.1372f, 1.47f);
	glColor3f(1.0f, 0.85f, 0.15f);
	glVertex2f(0.0f, 1.90f);
	glEnd();

	glBegin(GL_QUADS);
	glColor3f(0.20f, 0.80f, 0.90f);
	glVertex2f(-0.1117f, 1.55f);
	glVertex2f(0.1117f, 1.55f);
	glVertex2f(0.0989f, 1.59f);
	glVertex2f(-0.0989f, 1.59f);

	glColor3f(1.0f, 1.0f, 1.0f);
	glVertex2f(-0.0702f, 1.68f);
	glVertex2f(0.0702f, 1.68f);
	glVertex2f(0.0574f, 1.72f);
	glVertex2f(-0.0574f, 1.72f);
	glEnd();

	glBegin(GL_QUADS);
	glColor3f(1.0f, 0.80f, 0.10f);
	glVertex2f(-0.15f, 1.43f);
	glVertex2f(0.15f, 1.43f);
	glVertex2f(0.1436f, 1.45f);
	glVertex2f(-0.1436f, 1.45f);
	glEnd();

	boyEllipse(0.0f, 1.92f, 0.04f, 0.04f, 1.0f, 0.95f, 0.60f);
}
