#include <windows.h>
#include "glut.h"
#include <math.h>

float angleX = 20, angleY = 30;
int lastX, lastY;
bool isDragging = false;

void drawRoom() {
    glColor3f(0.7, 0.7, 0.7);

    glPushMatrix();
    glScalef(8, 0.1, 8);
    glutSolidCube(1);
    glPopMatrix();

    glColor3f(0.8, 0.8, 1);
    glPushMatrix();
    glTranslatef(0, 3, -4);
    glScalef(8, 6, 0.1);
    glutSolidCube(1);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-4, 3, 0);
    glScalef(0.1, 6, 8);
    glutSolidCube(1);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(4, 3, 0);
    glScalef(0.1, 6, 8);
    glutSolidCube(1);
    glPopMatrix();
}

void drawChair() {
    glColor3f(0.4, 0.2, 0.1);

    float x[4] = { -0.35, 0.35, -0.35, 0.35 };
    float z[4] = { -0.35, -0.35, 0.35, 0.35 };

    for (int i = 0; i < 4; i++) {
        glPushMatrix();
        glTranslatef(x[i], 0.4, z[i]);
        glScalef(0.1, 0.8, 0.1);
        glutSolidCube(1);
        glPopMatrix();
    }

    glPushMatrix();
    glTranslatef(0, 0.8, 0);
    glScalef(0.8, 0.1, 0.8);
    glutSolidCube(1);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0, 1.2, -0.35);
    glScalef(0.8, 0.8, 0.1);
    glutSolidCube(1);
    glPopMatrix();
}

void drawTable() {
    glColor3f(0.5, 0.3, 0.1);

    float x[4] = { -0.9, 0.9, -0.9, 0.9 };
    float z[4] = { -0.4, -0.4, 0.4, 0.4 };

    for (int i = 0; i < 4; i++) {
        glPushMatrix();
        glTranslatef(x[i], 0.5, z[i]);
        glScalef(0.1, 1, 0.1);
        glutSolidCube(1);
        glPopMatrix();
    }

    glPushMatrix();
    glTranslatef(0, 1.05, 0);
    glScalef(2, 0.1, 1);
    glutSolidCube(1);
    glPopMatrix();
}

void drawTeapot() {
    glColor3f(1, 1, 0);
    glutSolidTeapot(0.25);
}

void drawBall() {
    glColor3f(1, 0, 0);
    glutSolidSphere(0.2, 20, 20);
}

void mouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON) {
        isDragging = (state == GLUT_DOWN);
        lastX = x;
        lastY = y;
    }
}

void motion(int x, int y) {
    if (isDragging) {
        angleY += (x - lastX);
        angleX += (y - lastY);
        lastX = x;
        lastY = y;
        glutPostRedisplay();
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    glTranslatef(0, -2, -15);
    glRotatef(angleX, 1, 0, 0);
    glRotatef(angleY, 0, 1, 0);

    drawRoom();

    glPushMatrix();
    drawTable();

    glPushMatrix();
    glTranslatef(0, 1.3, 0);
    drawTeapot();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.7, 1.25, 0);
    drawBall();
    glPopMatrix();

    glPopMatrix();

    glPushMatrix();
    glTranslatef(0, 0, -3);
    drawTable();
    glPopMatrix();

    glPushMatrix(); glTranslatef(2, 0, 0); drawChair(); glPopMatrix();
    glPushMatrix(); glTranslatef(-2, 0, 0); drawChair(); glPopMatrix();
    glPushMatrix(); glTranslatef(0, 0, 2); drawChair(); glPopMatrix();
    glPushMatrix(); glTranslatef(0, 0, -3.2); drawChair(); glPopMatrix();

    glutSwapBuffers();
}

void init() {
    glEnable(GL_DEPTH_TEST);
    glClearColor(1, 1, 1, 1);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45, 800.0 / 600.0, 0.1, 100);

    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);

    glutCreateWindow("Nguyen Ngoc Doanh - 20222539");

    init();
    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutMotionFunc(motion);

    glutMainLoop();
    return 0;
}