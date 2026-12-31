#include <GL/freeglut.h>
#include <cmath>

#include <GL/freeglut.h>

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    // Aquarium water
    glColor3f(0.0f, 0.35f, 0.65f);
    glBegin(GL_QUADS);
    glVertex2f(-0.8f, -0.6f);
    glVertex2f(0.8f, -0.6f);
    glVertex2f(0.8f, 0.6f);
    glVertex2f(-0.8f, 0.6f);
    glEnd();

    // Aquarium glass border
    glColor3f(0.5f, 0.9f, 1.0f);
    glLineWidth(4.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(-0.8f, -0.6f);
    glVertex2f(0.8f, -0.6f);
    glVertex2f(0.8f, 0.6f);
    glVertex2f(-0.8f, 0.6f);
    glEnd();

    // Fish body
    glColor3f(1.0f, 0.65f, 0.0f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0.0f, 0.0f);
    for (int i = 0; i <= 360; i++)
    {
        float angle = i * 3.14159f / 180.0f;
        glVertex2f(
            0.16f * cos(angle),
            0.09f * sin(angle)
        );
    }
    glEnd();

    // Fish tail
    glColor3f(1.0f, 0.3f, 0.0f);
    glBegin(GL_TRIANGLES);
    glVertex2f(-0.14f, 0.0f);
    glVertex2f(-0.30f, 0.12f);
    glVertex2f(-0.30f, -0.12f);
    glEnd();

    // Fish eye
    glPointSize(5.0f);
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_POINTS);
    glVertex2f(0.08f, 0.03f);
    glEnd();

    glFlush();
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutInitWindowPosition(100, 100);

    glutCreateWindow("Interactive 3D Aquarium");

    glClearColor(0.0f, 0.05f, 0.15f, 1.0f);

    glutDisplayFunc(display);

    glutMainLoop();

    return 0;
}
