#include <stdio.h>
#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include <gl/GL.h>
#include <gl/glu.h>

// Person Colours
float person1ShirtR = 0.6f;
float person1ShirtG = 0.35f;
float person1ShirtB = 0.62f;

float person1BodyR = 0.97f;
float person1BodyG = 0.83f;
float person1BodyB = 0.65f;

float person1ShoeR = 0.56f;
float person1ShoeG = 0.4f;
float person1ShoeB = 0.3f;

// Line colour
float lineR = 0.001f;
float lineG = 0.001f;
float lineB = 0.001f;

// Helper function to draw the circular face/features
void drawFaceCircle(float x_center, float y_center, float radius_x, float radius_y, float r, float g, float b)
{
	glBegin(GL_TRIANGLE_FAN);
	glColor3f(r, g, b);

	glVertex2f(x_center, y_center);
	for (int i = 0; i <= 360; i += 5) // Steps of 5 for efficiency
	{
		float angle = i * 3.14159f / 180.0f;
		float x = x_center + (cos(angle) * radius_x);
		float y = y_center + (sin(angle) * radius_y);
		glVertex2f(x, y);
	}
	glEnd();
}

// Main drawing function (No parameters)
void PrasadHappyBirthdayPerson(void)
{
	drawFaceCircle(-0.09f, 0.64f, 0.23f, 0.25f, person1BodyR, person1BodyG, person1BodyB);
	drawFaceCircle(-0.12f, 0.66f, 0.02f, 0.02f, lineR, lineG, lineB);
	drawFaceCircle(0.04f, 0.68f, 0.02f, 0.02f, lineR, lineG, lineB);

	glBegin(GL_POLYGON);  // Shirt
	glColor3f(person1ShirtR, person1ShirtG, person1ShirtB);
	glVertex2f(-0.24f, 0.37f);
	glVertex2f(0.1f, 0.4f);
	glVertex2f(0.14f, -0.19f);
	glVertex2f(-0.27f, -0.23f);
	glVertex2f(-0.3f, 0.3f);
	glEnd();

	glBegin(GL_TRIANGLES); // Hand Left1
	glColor3f(person1BodyR, person1BodyG, person1BodyB);
	glVertex2f(0.1f, 0.4f);
	glVertex2f(0.2f, 0.23f);
	glVertex2f(0.11f, 0.16f);
	glEnd();

	glBegin(GL_POLYGON); // Hand Left2
	glColor3f(person1ShoeR, person1ShoeG, person1ShoeB);
	glVertex2f(0.2f, 0.2f);
	glVertex2f(0.45f, 0.41f);
	glVertex2f(0.51f, 0.35f);
	glVertex2f(0.31f, 0.14f);
	glVertex2f(0.2f, 0.13f);
	glEnd();

	glBegin(GL_POLYGON); // Hand Left palm
	glColor3f(person1BodyR, person1BodyG, person1BodyB);
	glVertex2f(0.45f, 0.44f);
	glVertex2f(0.45f, 0.55f);
	glVertex2f(0.48f, 0.49f);
	glVertex2f(0.53f, 0.6f);
	glVertex2f(0.59f, 0.61f);
	glVertex2f(0.63f, 0.5f);
	glVertex2f(0.52f, 0.34f);
	glEnd();

	glBegin(GL_QUADS); // Hand right1
	glColor3f(person1BodyR, person1BodyG, person1BodyB);
	glVertex2f(-0.34f, 0.26f);
	glVertex2f(-0.24f, 0.37f);
	glVertex2f(0.0f, 0.1f);
	glVertex2f(0.0f, -0.03f);
	glEnd();

	glBegin(GL_QUADS); // Hand right2
	glColor3f(person1BodyR, person1BodyG, person1BodyB);
	glVertex2f(0.0f, 0.1f);
	glVertex2f(0.29f, 0.3f);
	glVertex2f(0.34f, 0.22f);
	glVertex2f(0.0f, -0.03f);
	glEnd();

	glBegin(GL_POLYGON); // Hand right palm
	glColor3f(person1BodyR, person1BodyG, person1BodyB);
	glVertex2f(0.29f, 0.35f);
	glVertex2f(0.33f, 0.48f);
	glVertex2f(0.36f, 0.4f);
	glVertex2f(0.45f, 0.47f);
	glVertex2f(0.51f, 0.36f);
	glVertex2f(0.33f, 0.22f);
	glVertex2f(0.3f, 0.3f);
	glEnd();

	glBegin(GL_QUADS); // Leg Right part 1
	glColor3f(person1BodyR, person1BodyG, person1BodyB);
	glVertex2f(-0.24f, -0.22f);
	glVertex2f(-0.08f, -0.35f);
	glVertex2f(-0.05f, -0.47f);
	glVertex2f(-0.2f, -0.45f);
	glEnd();

	glBegin(GL_QUADS); // Leg Right part 2
	glColor3f(person1BodyR, person1BodyG, person1BodyB);
	glVertex2f(-0.2f, -0.45f);
	glVertex2f(-0.05f, -0.47f);
	glVertex2f(-0.27f, -0.69f);
	glVertex2f(-0.33f, -0.71f);
	glEnd();

	glBegin(GL_POLYGON); // Leg Right part 3
	glColor3f(person1BodyR, person1BodyG, person1BodyB);
	glVertex2f(-0.33f, -0.71f);
	glVertex2f(-0.27f, -0.69f);
	glVertex2f(-0.2f, -0.73f);
	glVertex2f(-0.14f, -0.88f);
	glVertex2f(-0.35f, -0.74f);
	glEnd();

	glBegin(GL_QUADS); // Leg Left part 1
	glColor3f(person1BodyR, person1BodyG, person1BodyB);
	glVertex2f(0.01f, -0.38f);
	glVertex2f(0.14f, -0.44f);
	glVertex2f(0.14f, -0.75f);
	glVertex2f(0.06f, -0.76f);
	glEnd();

	glBegin(GL_QUADS); // Leg Left part 2
	glColor3f(person1BodyR, person1BodyG, person1BodyB);
	glVertex2f(0.06f, -0.76f);
	glVertex2f(0.14f, -0.75f);
	glVertex2f(0.32f, -0.84f);
	glVertex2f(0.06f, -0.85f);
	glEnd();

	glBegin(GL_QUADS); // Pant
	glColor3f(person1ShirtR, person1ShirtG, person1ShirtB);
	glVertex2f(-0.24f, -0.22f);
	glVertex2f(0.12f, -0.19f);
	glVertex2f(0.14f, -0.44f);
	glVertex2f(-0.22f, -0.3f);
	glEnd();

	glBegin(GL_LINES);
	glColor3f(lineR, lineG, lineB);
	glVertex2f(-0.24f, -0.22f);
	glVertex2f(0.12f, -0.19f);
	glEnd();
}