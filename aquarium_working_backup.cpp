
#include <GL/freeglut.h>
#include <cmath>
#include <cstdlib>

// =====================================
// INTERACTIVE 3D AQUARIUM
// =====================================

// Window settings
int windowWidth = 1000;
int windowHeight = 700;

// Fish settings
float fishX = 0.0f;
float fishY = 0.0f;
float fishSpeed = 0.015f;
float fishScale = 1.0f;
float fishRotation = 0.0f;
int fishDirection = 1;
float tailAngle = 0.0f;

// Second fish
float fish2X = -1.0f;

// Aquarium settings
bool lightOn = true;
bool bubblesOn = true;
bool animationOn = true;

// Food settings
bool foodActive = false;
float foodX = 0.0f;
float foodY = 1.5f;

// Bubble settings
const int BUBBLE_COUNT = 15;
float bubbleX[BUBBLE_COUNT];
float bubbleY[BUBBLE_COUNT];
float bubbleSpeed[BUBBLE_COUNT];

// Texture
GLuint sandTexture;

// =====================================
// TEXTURE CREATION
// =====================================

void createTexture()
{
    const int size = 64;
    unsigned char data[size][size][3];

    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            bool pattern = ((i / 8 + j / 8) % 2 == 0);

            data[i][j][0] = pattern ? 170 : 125;
            data[i][j][1] = pattern ? 130 : 95;
            data[i][j][2] = pattern ? 75 : 55;
        }
    }

    glGenTextures(1, &sandTexture);
    glBindTexture(GL_TEXTURE_2D, sandTexture);

    glTexParameteri(GL_TEXTURE_2D,
        GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glTexParameteri(GL_TEXTURE_2D,
        GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB,
        size, size, 0, GL_RGB,
        GL_UNSIGNED_BYTE, data);
}

// =====================================
// LIGHTING
// =====================================

void setupLighting()
{
    GLfloat lightPosition[] = { 0.0f, 2.5f, 3.0f, 1.0f };
    GLfloat lightAmbient[] = { 0.3f, 0.3f, 0.3f, 1.0f };
    GLfloat lightDiffuse[] = { 0.9f, 0.9f, 0.9f, 1.0f };

    glLightfv(GL_LIGHT0, GL_POSITION, lightPosition);
    glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmbient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, lightDiffuse);

    if (lightOn)
    {
        glEnable(GL_LIGHTING);
        glEnable(GL_LIGHT0);
    }
    else
    {
        glDisable(GL_LIGHTING);
        glDisable(GL_LIGHT0);
    }
}

// =====================================
// 2D MIDPOINT CIRCLE ALGORITHM
// =====================================

void midpointCircle(float cx, float cy, float radius)
{
    int x = 0;
    int y = (int)radius;
    int p = 1 - y;

    glBegin(GL_POINTS);

    while (x <= y)
    {
        glVertex3f(cx + x, cy + y, 0.0f);
        glVertex3f(cx - x, cy + y, 0.0f);
        glVertex3f(cx + x, cy - y, 0.0f);
        glVertex3f(cx - x, cy - y, 0.0f);

        glVertex3f(cx + y, cy + x, 0.0f);
        glVertex3f(cx - y, cy + x, 0.0f);
        glVertex3f(cx + y, cy - x, 0.0f);
        glVertex3f(cx - y, cy - x, 0.0f);

        if (p < 0)
        {
            p += 2 * x + 3;
        }
        else
        {
            p += 2 * (x - y) + 5;
            y--;
        }

        x++;
    }

    glEnd();
}

// =====================================
// FISH DRAWING
// =====================================

void drawFish(float x, float y,
    float r, float g, float b,
    float scale)
{
    glPushMatrix();

    // 3D Translation
    glTranslatef(x, y, 0.0f);

    // 3D Rotation
    glRotatef(fishRotation, 0, 1, 0);

    // 3D Scaling
    glScalef(scale, scale, scale);

    // Fish body - 3D sphere
    glPushMatrix();

    glColor3f(r, g, b);
    glScalef(0.38f, 0.20f, 0.16f);
    glutSolidSphere(1.0, 30, 30);

    glPopMatrix();

    // Fish tail
    glPushMatrix();

    glTranslatef(-0.32f, 0.0f, 0.0f);
    glRotatef(tailAngle, 0, 1, 0);

    glColor3f(r * 0.7f, g * 0.7f, b * 0.7f);

    glBegin(GL_TRIANGLES);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(-0.30f, 0.20f, 0.0f);
    glVertex3f(-0.30f, -0.20f, 0.0f);
    glEnd();

    glPopMatrix();

    // Fish eye
    glColor3f(1.0f, 1.0f, 1.0f);

    glPushMatrix();
    glTranslatef(0.22f, 0.06f, 0.13f);
    glutSolidSphere(0.045f, 12, 12);

    glColor3f(0.0f, 0.0f, 0.0f);
    glTranslatef(0.015f, 0.0f, 0.035f);
    glutSolidSphere(0.020f, 10, 10);
    glPopMatrix();

    glPopMatrix();
}

// =====================================
// AQUARIUM TANK
// =====================================

void drawTank()
{
    // Back wall
    glColor3f(0.0f, 0.25f, 0.48f);

    glBegin(GL_QUADS);
    glVertex3f(-2.0f, -1.3f, -1.0f);
    glVertex3f(2.0f, -1.3f, -1.0f);
    glVertex3f(2.0f, 1.3f, -1.0f);
    glVertex3f(-2.0f, 1.3f, -1.0f);
    glEnd();

    // Sand texture on bottom
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, sandTexture);

    glColor3f(1.0f, 1.0f, 1.0f);

    glBegin(GL_QUADS);
    glTexCoord2f(0, 0);
    glVertex3f(-2, -1.3f, -1);

    glTexCoord2f(4, 0);
    glVertex3f(2, -1.3f, -1);

    glTexCoord2f(4, 4);
    glVertex3f(2, -1.3f, 1);

    glTexCoord2f(0, 4);
    glVertex3f(-2, -1.3f, 1);
    glEnd();

    glDisable(GL_TEXTURE_2D);

    // Tank border - GL_LINE_LOOP
    glColor3f(0.5f, 0.9f, 1.0f);
    glLineWidth(3.0f);

    glBegin(GL_LINE_LOOP);
    glVertex3f(-2, -1.3f, 1);
    glVertex3f(2, -1.3f, 1);
    glVertex3f(2, 1.3f, 1);
    glVertex3f(-2, 1.3f, 1);
    glEnd();

    // GL_LINES - decorative lines
    glBegin(GL_LINES);
    glVertex3f(-2, 1.3f, 1);
    glVertex3f(-2, 1.3f, -1);

    glVertex3f(2, 1.3f, 1);
    glVertex3f(2, 1.3f, -1);

    glVertex3f(-2, -1.3f, 1);
    glVertex3f(-2, -1.3f, -1);

    glVertex3f(2, -1.3f, 1);
    glVertex3f(2, -1.3f, -1);
    glEnd();

    // GL_TRIANGLE_STRIP - decorative surface
    glColor3f(0.1f, 0.6f, 0.8f);

    glBegin(GL_TRIANGLE_STRIP);
    glVertex3f(-2, 1.15f, 0.8f);
    glVertex3f(-2, 1.28f, 0.8f);
    glVertex3f(-1, 1.15f, 0.8f);
    glVertex3f(-1, 1.28f, 0.8f);
    glVertex3f(0, 1.15f, 0.8f);
    glVertex3f(0, 1.28f, 0.8f);
    glVertex3f(1, 1.15f, 0.8f);
    glVertex3f(1, 1.28f, 0.8f);
    glVertex3f(2, 1.15f, 0.8f);
    glVertex3f(2, 1.28f, 0.8f);
    glEnd();
}

// =====================================
// AQUATIC PLANTS
// =====================================

void drawPlants()
{
    for (int k = 0; k < 5; k++)
    {
        float x = -1.7f + k * 0.8f;

        glColor3f(0.1f, 0.75f, 0.25f);

        // GL_LINE_STRIP
        glLineWidth(4.0f);

        glBegin(GL_LINE_STRIP);
        glVertex3f(x, -1.2f, 0.0f);
        glVertex3f(x + 0.08f, -0.8f, 0.0f);
        glVertex3f(x - 0.05f, -0.4f, 0.0f);
        glVertex3f(x + 0.08f, 0.0f, 0.0f);
        glEnd();

        // GL_TRIANGLES
        glColor3f(0.0f, 0.8f, 0.2f);

        glBegin(GL_TRIANGLES);
        glVertex3f(x, -0.7f, 0.0f);
        glVertex3f(x - 0.3f, -0.4f, 0.0f);
        glVertex3f(x - 0.05f, -0.9f, 0.0f);
        glEnd();

        // GL_TRIANGLE_FAN
        glColor3f(0.0f, 0.6f, 0.25f);

        glBegin(GL_TRIANGLE_FAN);
        glVertex3f(x, -0.4f, 0.0f);

        for (int i = 0; i <= 360; i += 30)
        {
            float a = i * 3.14159f / 180.0f;

            glVertex3f(
                x + 0.12f * cos(a),
                -0.4f + 0.12f * sin(a),
                0.0f
            );
        }
        glEnd();
    }
}

// =====================================
// ROCKS
// =====================================

void drawRocks()
{
    glColor3f(0.35f, 0.35f, 0.4f);

    glPushMatrix();
    glTranslatef(-1.4f, -1.05f, 0.1f);
    glScalef(0.4f, 0.25f, 0.3f);
    glutSolidSphere(1.0, 20, 20);
    glPopMatrix();

    glColor3f(0.45f, 0.35f, 0.3f);

    glPushMatrix();
    glTranslatef(1.3f, -1.08f, 0.1f);
    glScalef(0.35f, 0.22f, 0.3f);
    glutSolidSphere(1.0, 20, 20);
    glPopMatrix();
}

// =====================================
// BUBBLES
// =====================================

void drawBubbles()
{
    if (!bubblesOn)
        return;

    glColor3f(0.7f, 0.9f, 1.0f);

    for (int i = 0; i < BUBBLE_COUNT; i++)
    {
        glPushMatrix();

        glTranslatef(bubbleX[i], bubbleY[i], 0.3f);

        glutSolidSphere(0.035f, 12, 12);

        glPopMatrix();
    }
}

// =====================================
// FISH FOOD
// =====================================

void drawFood()
{
    if (!foodActive)
        return;

    glColor3f(1.0f, 0.8f, 0.0f);

    glPushMatrix();

    glTranslatef(foodX, foodY, 0.2f);

    glutSolidSphere(0.055f, 12, 12);

    glPopMatrix();
}

// =====================================
// 2D CIRCLE TEST
// =====================================


void drawCircleExample()
{
    glDisable(GL_LIGHTING);

    glColor3f(0.8f, 0.95f, 1.0f);

    glPushMatrix();

    glScalef(0.01f, 0.01f, 0.01f);

    midpointCircle(-170, 95, 10);

    glPopMatrix();

    glEnable(GL_LIGHTING);
}


// =====================================
// DISPLAY FUNCTION
// =====================================

void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glTranslatef(0.0f, 0.0f, -5.5f);

    setupLighting();

    drawTank();
    drawPlants();
    drawRocks();

    drawFish(fishX, fishY,
        1.0f, 0.45f, 0.05f, fishScale);

    drawFish(fish2X, 0.45f,
        0.2f, 0.8f, 1.0f, 0.7f);

    drawBubbles();
    drawFood();

    glDisable(GL_LIGHTING);
    drawCircleExample();

    glutSwapBuffers();
}

// =====================================
// ANIMATION UPDATE
// =====================================

void update(int value)
{
    if (animationOn)
    {
        // Fish swimming
        if (foodActive)
        {
            float dx = foodX - fishX;
            fishX += (dx > 0 ? 1 : -1) * 0.012f;

            if (fabs(dx) < 0.12f && foodY < fishY + 0.15f)
            {
                foodActive = false;
            }
        }
        else
        {
            fishX += fishSpeed * fishDirection;

            if (fishX > 1.45f || fishX < -1.45f)
            {
                fishDirection *= -1;
            }
        }

        // Tail animation
        tailAngle += 5.0f;

        if (tailAngle > 30.0f)
            tailAngle = -30.0f;

        // Second fish
        fish2X += 0.008f;

        if (fish2X > 1.5f)
            fish2X = -1.5f;

        // Bubble animation
        for (int i = 0; i < BUBBLE_COUNT; i++)
        {
            bubbleY[i] += bubbleSpeed[i];

            if (bubbleY[i] > 1.15f)
            {
                bubbleY[i] = -1.1f;
            }
        }

        // Food falling
        if (foodActive)
        {
            foodY -= 0.008f;

            if (foodY < -1.1f)
                foodActive = false;
        }
    }

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

// =====================================
// KEYBOARD CONTROLS
// =====================================

void keyboard(unsigned char key, int x, int y)
{
    switch (key)
    {
    case 'f':
    case 'F':
        foodActive = true;
        foodX = fishX + 0.5f;
        foodY = 1.1f;
        break;

    case 'b':
    case 'B':
        bubblesOn = !bubblesOn;
        break;

    case 'l':
    case 'L':
        lightOn = !lightOn;
        break;

    case 'r':
    case 'R':
        fishRotation += 15.0f;
        break;

    case '+':
        fishScale += 0.1f;
        break;

    case '-':
        if (fishScale > 0.3f)
            fishScale -= 0.1f;
        break;

    case ' ':
        animationOn = !animationOn;
        break;

    case 27:
        exit(0);
        break;
    }

    glutPostRedisplay();
}

// =====================================
// SPECIAL KEYBOARD CONTROLS
// =====================================

void specialKeys(int key, int x, int y)
{
    switch (key)
    {
    case GLUT_KEY_LEFT:
        fishX -= 0.1f;
        break;

    case GLUT_KEY_RIGHT:
        fishX += 0.1f;
        break;

    case GLUT_KEY_UP:
        fishY += 0.1f;
        break;

    case GLUT_KEY_DOWN:
        fishY -= 0.1f;
        break;
    }

    glutPostRedisplay();
}

// =====================================
// INITIALIZATION
// =====================================

void initialize()
{
    glClearColor(0.0f, 0.05f, 0.15f, 1.0f);

    glEnable(GL_DEPTH_TEST);

    glEnable(GL_NORMALIZE);

    glEnable(GL_COLOR_MATERIAL);

    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    float aspect = (float)windowWidth / windowHeight;

    glFrustum(-2.0 * aspect, 2.0 * aspect,
        -2.0, 2.0, 2.0, 20.0);

    glMatrixMode(GL_MODELVIEW);

    // Initialize bubbles
    for (int i = 0; i < BUBBLE_COUNT; i++)
    {
        bubbleX[i] = -1.7f + (rand() % 340) / 100.0f;
        bubbleY[i] = -1.0f + (rand() % 200) / 100.0f;
        bubbleSpeed[i] = 0.005f + (rand() % 10) / 1000.0f;
    }

    createTexture();
}

// =====================================
// MAIN FUNCTION
// =====================================

int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(
        GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH
    );

    glutInitWindowSize(windowWidth, windowHeight);

    glutInitWindowPosition(100, 50);

    glutCreateWindow(
        "Interactive 3D Aquarium with Fish Feeding System"
    );

    initialize();

    glutDisplayFunc(display);

    glutKeyboardFunc(keyboard);

    glutSpecialFunc(specialKeys);

    glutTimerFunc(16, update, 0);

    glutMainLoop();

    return 0;
}
