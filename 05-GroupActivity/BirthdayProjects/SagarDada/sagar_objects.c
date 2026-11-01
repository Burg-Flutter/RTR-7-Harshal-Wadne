#include <stdio.h>
#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include <gl/GL.h>
#include <gl/glu.h>

void renderCake(float xPoint, float yPoint, float size, float cakeBaseRadius)
{

	float scale = size / 100.0f;

	// base layer

	glColor3f(1.0f, 1.0f, 1.0f);

	glBegin(GL_QUADS);

	glVertex2f(xPoint + (-0.15f * scale), yPoint + (0.0f * scale));

	glVertex2f(xPoint + (0.15f * scale), yPoint + (0.0f * scale));

	glVertex2f(xPoint + (0.15f * scale), yPoint + (-0.3f * scale));

	glVertex2f(xPoint + (-0.15f * scale), yPoint + (-0.3f * scale));

	glEnd();

	// base top circle

	glColor3f(0.05f, 1.0f, 1.0f);

	glBegin(GL_TRIANGLE_FAN);

	glVertex2f(xPoint, yPoint);

	float radius = cakeBaseRadius * scale;

	for (int i = 0; i <= 360; i++)
	{
		float angle = i * 3.14159f / 180.0f;

		float x = xPoint + cos(angle) * radius * 1.5f;

		float y = yPoint + sin(angle) * radius / 2.0f;

		glVertex2f(x, y);
	}

	glEnd();

	// base bottom circle

	glColor3f(1.0f, 1.0f, 1.0f);

	glBegin(GL_TRIANGLE_FAN);

	float baseBottomY = yPoint + (-0.3f * scale);

	glVertex2f(xPoint, baseBottomY);

	for (int i = 0; i <= 360; i++)
	{
		float angle = i * 3.14159f / 180.0f;

		float x = xPoint + cos(angle) * radius * 1.5f;

		float y = baseBottomY + sin(angle) * radius / 2.0f;

		glVertex2f(x, y);
	}

	glEnd();

	// second layer bottom circle

	glColor3f(1.0f, 1.0f, 1.0f);

	glBegin(GL_TRIANGLE_FAN);

	float layer2BottomY = yPoint;
	float layer2BottomRadius = (cakeBaseRadius - 0.033f) * scale;

	glVertex2f(xPoint, layer2BottomY);

	for (int i = 0; i <= 360; i++)
	{
		float angle = i * 3.14159f / 180.0f;

		float x = xPoint + cos(angle) * layer2BottomRadius * 1.5f;

		float y = layer2BottomY + sin(angle) * layer2BottomRadius / 2.0f;

		glVertex2f(x, y);
	}

	glEnd();

	// second layer

	glColor3f(1.0f, 1.0f, 1.0f);

	glBegin(GL_QUADS);

	glVertex2f(xPoint + (-0.1f * scale), yPoint + (0.0f * scale));

	glVertex2f(xPoint + (0.1f * scale), yPoint + (0.0f * scale));

	glVertex2f(xPoint + (0.1f * scale), yPoint + (0.2f * scale));

	glVertex2f(xPoint + (-0.1f * scale), yPoint + (0.2f * scale));

	glEnd();

	// second layer top circle

	glColor3f(0.05f, 1.0f, 1.0f);

	glBegin(GL_TRIANGLE_FAN);

	float layer2Y = yPoint + (0.2f * scale);
	float layer2Radius = (cakeBaseRadius - 0.033f) * scale;

	glVertex2f(xPoint, layer2Y);

	for (int i = 0; i <= 360; i++)
	{
		float angle = i * 3.14159f / 180.0f;

		float x = xPoint + cos(angle) * layer2Radius * 1.5f;

		float y = layer2Y + sin(angle) * layer2Radius / 2.0f;

		glVertex2f(x, y);
	}

	glEnd();

	// top layer bottom circle

	glColor3f(1.0f, 1.0f, 1.0f);

	glBegin(GL_TRIANGLE_FAN);

	float topBottomY = yPoint + (0.2f * scale);
	float topLayerRadius = (cakeBaseRadius - 0.058f) * scale;

	glVertex2f(xPoint, topBottomY);

	for (int i = 0; i <= 360; i++)
	{
		float angle = i * 3.14159f / 180.0f;

		float x = xPoint + cos(angle) * topLayerRadius * 1.5f;

		float y = topBottomY + sin(angle) * topLayerRadius / 2.0f;

		glVertex2f(x, y);
	}

	glEnd();

	//  top layer

	glColor3f(1.0f, 1.0f, 1.0f);

	glBegin(GL_QUADS);

	glVertex2f(xPoint + (-0.063f * scale), yPoint + (0.2f * scale));

	glVertex2f(xPoint + (0.063f * scale), yPoint + (0.2f * scale));

	glVertex2f(xPoint + (0.063f * scale), yPoint + (0.35f * scale));

	glVertex2f(xPoint + (-0.063f * scale), yPoint + (0.35f * scale));

	glEnd();

	// top ellipsis

	glColor3f(0.05f, 1.0f, 1.0f);

	glBegin(GL_TRIANGLE_FAN);

	float topY = yPoint + (0.35f * scale);
	float topRadius = (cakeBaseRadius - 0.058f) * scale;

	glVertex2f(xPoint, topY);

	for (int i = 0; i <= 360; i++)
	{
		float angle = i * 3.14159f / 180.0f;

		float x = xPoint + cos(angle) * topRadius * 1.5f;

		float y = topY + sin(angle) * topRadius / 2.0f;

		glVertex2f(x, y);
	}

	glEnd();
}

void renderCandle(float xPoint, float yPoint, float size)
{
	float scale = size / 100.0f;

	// candle flame

	glColor3f(1.0f, 1.0f, 0.0f);

	glBegin(GL_TRIANGLE_FAN);

	float flameX = xPoint + (0.01f * scale);
	float flameY = yPoint + (0.0f * scale);

	glVertex2f(flameX, flameY);

	float flameRadius = 0.005f * scale;

	for (int i = 0; i <= 360; i++)
	{
		float angle = i * 3.14159f / 180.0f;

		float x = flameX + cos(angle) * flameRadius;

		float y = flameY + sin(angle) * flameRadius * 8.0f;

		glVertex2f(x, y);
	}

	glEnd();

	// candle body

	glColor3f(1.0f, 1.0f, 1.0f);

	glBegin(GL_QUADS);

	glVertex2f(xPoint + (0.0f * scale), yPoint + (0.0f * scale));

	glVertex2f(xPoint + (0.02f * scale), yPoint + (0.0f * scale));

	glVertex2f(xPoint + (0.02f * scale), yPoint + (-0.15f * scale));

	glVertex2f(xPoint + (0.0f * scale), yPoint + (-0.15f * scale));

	glEnd();
}

void renderBalloon(float xPoint, float yPoint, float size, float colorR, float colorG, float colorB)
{
	float scale = size / 100.0f;

	float radiusX = 0.30f * scale;
	float radiusY = 0.50f * scale;

	// string
	glColor3f(1.0f, 1.0f, 1.0f);

	glLineWidth(2.0f);

	glBegin(GL_LINES);

	glVertex2f(xPoint, yPoint - (radiusY * 1.5f));

	glVertex2f(xPoint, yPoint - radiusY - (0.8f * scale));

	glEnd();

	glLineWidth(1.0f);

	// ballonn

	glColor3f(colorR, colorG, colorB);

	glBegin(GL_TRIANGLE_FAN);

	glVertex2f(xPoint, yPoint);

	for (int i = 0; i <= 360; i++)
	{
		float angle = i * 3.14159265f / 180.0f;

		float x = xPoint + cosf(angle) * (radiusX);
		float y = yPoint + sinf(angle) * (radiusY * 1.5f);

		glVertex2f(x, y);
	}

	glEnd();
}

void renderPerson(float xPoint, float yPoint, float size)
{
	float scale = size / 100.0f;

	// face
	glColor3f(1.0, 1.0, 1.0f);

	float centerX = xPoint + (0.060f * scale);
	float centerY = yPoint + (0.2f * scale);
	float radius = 0.1f * scale;

	glBegin(GL_TRIANGLE_FAN);
	// 1. Establish the center anchor point
	glVertex2f(centerX, centerY);

	// 2. Wrap around 360 degrees to plot the outer edge
	for (int i = 0; i <= 361; i++)
	{
		// Convert degrees to radians for cos() and sin()
		float angle = i * 3.14159f / 180.0f;

		float x = centerX + (cos(angle) * radius);
		float y = centerY + (sin(angle) * radius * 1.7f);

		glVertex2f(x, y);
	}
	glEnd();

	// left eye
	glColor3f(0.1, 0.1, 0.1f);

	centerX = xPoint + (0.020f * scale);
	centerY = yPoint + (0.25f * scale);
	radius = 0.01f * scale;

	glBegin(GL_TRIANGLE_FAN);
	// 1. Establish the center anchor point
	glVertex2f(centerX, centerY);

	// 2. Wrap around 360 degrees to plot the outer edge
	for (int i = 0; i <= 361; i++)
	{
		// Convert degrees to radians for cos() and sin()
		float angle = i * 3.14159f / 180.0f;

		float x = centerX + (cos(angle) * radius);
		float y = centerY + (sin(angle) * radius * 1.7f);

		glVertex2f(x, y);
	}
	glEnd();

	// right eye
	glColor3f(0.1, 0.1, 0.1f);

	centerX = xPoint + (0.1f * scale);
	centerY = yPoint + (0.25f * scale);
	radius = 0.01f * scale;

	glBegin(GL_TRIANGLE_FAN);
	// 1. Establish the center anchor point
	glVertex2f(centerX, centerY);

	// 2. Wrap around 360 degrees to plot the outer edge
	for (int i = 0; i <= 361; i++)
	{
		// Convert degrees to radians for cos() and sin()
		float angle = i * 3.14159f / 180.0f;

		float x = centerX + (cos(angle) * radius);
		float y = centerY + (sin(angle) * radius * 1.7f);

		glVertex2f(x, y);
	}
	glEnd();

	// mouth
	glColor3f(0.1, 0.1, 0.1f);

	centerX = xPoint + (0.060f * scale);
	centerY = yPoint + (0.15f * scale);
	radius = 0.03f * scale;

	glBegin(GL_TRIANGLE_FAN);
	// 1. Establish the center anchor point
	glVertex2f(centerX, centerY);

	// 2. Wrap around 360 degrees to plot the outer edge
	for (int i = 180; i <= 361; i++)
	{
		// Convert degrees to radians for cos() and sin()
		float angle = i * 3.14159f / 180.0f;

		float x = centerX + (cos(angle) * radius);
		float y = centerY + (sin(angle) * radius * 1.7f);

		glVertex2f(x, y);
	}
	glEnd();

	// hand right
	glColor3f(1.0, 1.0, 1.0f);

	glBegin(GL_QUADS);

	glVertex2f((xPoint + ((0.2f) * scale)), (yPoint) + (0.0f * scale));
	glVertex2f((xPoint + ((0.2f) * scale)), (yPoint) - (0.15f * scale));
	glVertex2f((xPoint + ((0.27f) * scale)), (yPoint) - (0.25f * scale));
	glVertex2f((xPoint + ((0.35f) * scale)), (yPoint) - (0.25f * scale));

	glVertex2f((xPoint + ((0.27f) * scale)), (yPoint) - (0.25f * scale));
	glVertex2f((xPoint + ((0.35f) * scale)), (yPoint) - (0.25f * scale));
	glVertex2f((xPoint + ((0.15f) * scale)), (yPoint) - (0.47f * scale));
	glVertex2f((xPoint + ((0.07f) * scale)), (yPoint) - (0.45f * scale));

	glEnd();

	// shirt
	glColor3f(0.228, 0.0f, 0.0f);

	glBegin(GL_QUADS);

	// glVertex2f(VALUE_FROM_PERCENT((xPoint - 0.075f), size), VALUE_FROM_PERCENT((yPoint), size));
	// glVertex2f(VALUE_FROM_PERCENT((xPoint + (0.2f)), size), VALUE_FROM_PERCENT((yPoint), size));
	// glVertex2f(VALUE_FROM_PERCENT((xPoint + (0.205f)), size), VALUE_FROM_PERCENT((yPoint - (0.6f)), size));
	// glVertex2f(VALUE_FROM_PERCENT((xPoint - 0.080f), size), VALUE_FROM_PERCENT((yPoint - (0.6f)), size));

	glVertex2f((xPoint - (0.075f * scale)), (yPoint) + (0.0f * scale));
	glVertex2f((xPoint + ((0.2f) * scale)), (yPoint) + (0.0f * scale));
	glVertex2f((xPoint + ((0.205f) * scale)), (yPoint) - (0.6f * scale));
	glVertex2f((xPoint - (0.080f * scale)), (yPoint) - (0.6f * scale));

	glEnd();

	// hand left
	glColor3f(1.0, 1.0, 1.0f);

	glBegin(GL_QUADS);

	glVertex2f((xPoint - (0.075f * scale)), (yPoint) - (0.0f * scale));
	glVertex2f((xPoint - (0.075f * scale)), (yPoint) - (0.15f * scale));
	glVertex2f((xPoint - (0.15f * scale)), (yPoint) - (0.25f * scale));
	glVertex2f((xPoint - (0.24f * scale)), (yPoint) - (0.25f * scale));

	// red
	// glColor3f(1.0f, 0.0f, 0.0f);
	glVertex2f((xPoint - (0.15f * scale)), (yPoint) - (0.25f * scale));
	// green
	// glColor3f(0.0f, 1.0f, 0.0f);
	glVertex2f((xPoint - (0.24f * scale)), (yPoint) - (0.25f * scale));
	// white
	// glColor3f(1.0f, 1.0f, 1.0f);
	glVertex2f((xPoint - (0.075f * scale)), (yPoint) - (0.45f * scale));
	// blue
	// glColor3f(0.0f, 0.0f, 1.0f);
	glVertex2f((xPoint - (0.075f * scale)), (yPoint) - (0.35f * scale));

	glEnd();

	// leg1
	glColor3f(0.255f, 0.253f, 0.208f);

	glBegin(GL_QUADS);

	// red
	// glColor3f(1.0f, 0.0f, 0.0f);
	glVertex2f((xPoint) + (0.05f * scale), (yPoint) - (0.6f * scale));
	// green
	// glColor3f(0.0f, 1.0f, 0.0f);
	glVertex2f((xPoint) - (0.075f * scale), (yPoint) - (0.6f * scale));
	// blue
	// glColor3f(0.0f, 0.0f, 1.0f);
	glVertex2f((xPoint) - (0.075f * scale), (yPoint) - (1.0f * scale));
	// white
	// glColor3f(1.0f, 1.0f, 1.0f);
	glVertex2f((xPoint) + (0.0f * scale), (yPoint) - (1.0f * scale));

	glEnd();

	// leg2
	glBegin(GL_QUADS);

	// red
	// glColor3f(1.0f, 0.0f, 0.0f);
	glVertex2f((xPoint + 0.075f * scale), (yPoint - (0.6f * scale)));
	// green
	// glColor3f(0.0f, 1.0f, 0.0f);
	glVertex2f((xPoint + 0.2f * scale), (yPoint - (0.6f * scale)));
	// blue
	// glColor3f(0.0f, 0.0f, 1.0f);
	glVertex2f((xPoint + 0.2f * scale), (yPoint - (1.0f * scale)));
	// white
	// glColor3f(1.0f, 1.0f, 1.0f);
	glVertex2f((xPoint + 0.125f * scale), (yPoint - (1.0f * scale)));

	glEnd();

	// shoe1
	glColor3f(0.1f, 0.1f, 0.1f);

	glBegin(GL_QUADS);

	// red
	// glColor3f(1.0f, 0.0f, 0.0f);
	glVertex2f((xPoint * scale), yPoint - (1.0f * scale));
	// green
	// glColor3f(0.0f, 1.0f, 0.0f);
	glVertex2f((xPoint - 0.075f * scale), yPoint - (1.0f * scale));
	// blue
	// glColor3f(0.0f, 0.0f, 1.0f);
	glVertex2f((xPoint - 0.135f * scale), yPoint - (1.1f * scale));
	// white
	// glColor3f(1.0f, 1.0f, 1.0f);
	glVertex2f((xPoint * scale), yPoint - (1.1f * scale));

	glEnd();

	// shoe2
	glBegin(GL_QUADS);

	// red
	// glColor3f(1.0f, 0.0f, 0.0f);
	glVertex2f((xPoint + 0.125f * scale), yPoint - (1.0f * scale));
	// green
	// glColor3f(0.0f, 1.0f, 0.0f);
	glVertex2f((xPoint + 0.2f * scale), yPoint - (1.0f * scale));
	// blue
	// glColor3f(0.0f, 0.0f, 1.0f);
	glVertex2f((xPoint + 0.25f * scale), yPoint - (1.1f * scale));
	// white
	// glColor3f(1.0f, 1.0f, 1.0f);
	glVertex2f((xPoint + 0.125f * scale), yPoint - (1.1f * scale));

	glEnd();
}
