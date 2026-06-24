#define _CRT_SECURE_NO_WARNINGS
#include <GL/glut.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

int winWidth = 800, winHeight = 600;
float camRadius = 15.0f;
float camAngleY = 0.0f;
float camAngleX = 0.5f;
float rotCore = 0.0f;

float rotE1 = 0.0f;
float rotE2 = 120.0f;
float rotE3 = 240.0f;
float electronSpeed = 1.0f;

bool lightOn = true;
bool clipOn = false;

GLuint texture[1];
GLUquadricObj* quadric = NULL;


#define imageWidth 64
#define imageHeight 64
GLubyte image[3 * imageWidth * imageHeight];

void makeTexture() {
    for (int i = 0; i < imageWidth; i++) {
        float ti = 2.0 * 3.14159265 * i / imageWidth;
        for (int j = 0; j < imageHeight; j++) {
            float tj = 2.0 * 3.14159265 * j / imageHeight;
            image[3 * (imageHeight * i + j)] = (GLubyte)127 * (1.0 + sin(ti));
            image[3 * (imageHeight * i + j) + 1] = (GLubyte)127 * (1.0 + cos(2 * tj));
            image[3 * (imageHeight * i + j) + 2] = (GLubyte)255;
        }
    }
}

void createcircle(float r) {
    glBegin(GL_LINES);

    for (float i = 0; i < 6.28f; i += 0.05f) {
        float x1 = r * cos(i);
        float y1 = r * sin(i);
        glVertex3f(x1, y1, 0);

        float x2 = r * cos(i + 0.05f);
        float y2 = r * sin(i + 0.05f);
        glVertex3f(x2, y2, 0);
    }
    glEnd();
}


void drawAxis(double length) {
    glPushMatrix();
    glBegin(GL_LINES);
    glVertex3d(0, 0, -length);
    glVertex3d(0, 0, length);
    glEnd();
    glPopMatrix();
}


void initLights() {
    GLfloat ambient0[] = { 0.2, 0.2, 0.2, 1.0 };
    GLfloat diffuse0[] = { 0.5, 0.5, 0.5, 1.0 };
    GLfloat position0[] = { 10.0, 10.0, 10.0, 0.0 };

    GLfloat diffuse1[] = { 0.0, 0.8, 1.0, 1.0 };
    GLfloat position1[] = { 0.0, 0.0, 0.0, 1.0 };

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_LIGHT1);

    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient0);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse0);
    glLightfv(GL_LIGHT0, GL_POSITION, position0);

    glLightfv(GL_LIGHT1, GL_DIFFUSE, diffuse1);
    glLightfv(GL_LIGHT1, GL_POSITION, position1);

    GLfloat mat_specular[] = { 1.0, 1.0, 1.0, 1.0 };
    GLfloat mat_shininess[] = { 50.0 };
    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
    glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    glEnable(GL_COLOR_MATERIAL);
}

void init() {
    glClearColor(0.05f, 0.05f, 0.05f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glShadeModel(GL_SMOOTH);


    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_COLOR);


    makeTexture();
    glGenTextures(1, &texture[0]);
    glBindTexture(GL_TEXTURE_2D, texture[0]);
    glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, 3, imageWidth, imageHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, image);

    quadric = gluNewQuadric();
    gluQuadricDrawStyle(quadric, GLU_FILL);
    gluQuadricTexture(quadric, GL_TRUE);
    gluQuadricNormals(quadric, GLU_SMOOTH);

    initLights();
}

void drawOrbitAndElectron(float tiltAngleX, float tiltAngleY, float rotE, float radius, float r, float g, float b) {
    glPushMatrix();
    glRotatef(tiltAngleX, 1.0f, 0.0f, 0.0f);
    glRotatef(tiltAngleY, 0.0f, 1.0f, 0.0f);

    glDisable(GL_LIGHTING);
    glColor4f(0.5f, 0.5f, 0.5f, 0.3f); 
    createcircle(radius);
    glEnable(GL_LIGHTING);

    glRotatef(rotE, 0.0f, 0.0f, 1.0f);
    glTranslatef(radius, 0.0f, 0.0f);

    glColor3f(r, g, b);
    glutSolidSphere(0.4, 20, 20);
    glPopMatrix();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    float camX = camRadius * cos(camAngleX) * sin(camAngleY);
    float camY = camRadius * sin(camAngleX);
    float camZ = camRadius * cos(camAngleX) * cos(camAngleY);
    gluLookAt(camX, camY, camZ, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);

    glDisable(GL_LIGHTING);
    glPushMatrix();
    glColor3d(0, 0, 1); drawAxis(8);
    glRotated(90, 0, 1, 0); glColor3d(1, 0, 0); drawAxis(8);
    glRotated(-90, 1, 0, 0); glColor3d(0, 1, 0); drawAxis(8);
    glPopMatrix();
    glEnable(GL_LIGHTING);


    GLdouble eqn[4] = { 0.0, 1.0, 0.0, 0.0 };
    if (clipOn) {
        glClipPlane(GL_CLIP_PLANE0, eqn);
        glEnable(GL_CLIP_PLANE0);
    }

    glPushMatrix();
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    glRotatef(rotCore, 0.0f, 0.0f, 1.0f);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texture[0]);
    glColor4f(1.0f, 1.0f, 1.0f, 0.9f);
    gluSphere(quadric, 1.5, 50, 50);
    glDisable(GL_TEXTURE_2D);
    glPopMatrix();

    if (clipOn) glDisable(GL_CLIP_PLANE0);


    drawOrbitAndElectron(60.0f, 0.0f, rotE1, 4.0f, 1.0f, 0.2f, 0.2f);
    drawOrbitAndElectron(-60.0f, 45.0f, rotE2, 5.5f, 0.2f, 1.0f, 0.2f);
    drawOrbitAndElectron(0.0f, 90.0f, rotE3, 7.0f, 0.8f, 0.8f, 0.1f);

    glutSwapBuffers();
}

void update(int value) {
    rotCore += 0.5f;
    if (rotCore > 360.0f) rotCore -= 360.0f;

    rotE1 += 2.0f * electronSpeed;
    rotE2 += 1.5f * electronSpeed;
    rotE3 += 2.5f * electronSpeed;

    if (rotE1 > 360.0f) rotE1 -= 360.0f;
    if (rotE2 > 360.0f) rotE2 -= 360.0f;
    if (rotE3 > 360.0f) rotE3 -= 360.0f;

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

void keyboard(unsigned char key, int x, int y) {
    switch (key) {
    case 'a': camAngleY -= 0.1f; break;
    case 'd': camAngleY += 0.1f; break;
    case 'w': camRadius -= 0.5f; break;
    case 's': camRadius += 0.5f; break;

    case 'c': case 'C':
        clipOn = !clipOn;
        break;

    case 13: 
        lightOn = !lightOn;
        if (lightOn) glEnable(GL_LIGHT1);
        else glDisable(GL_LIGHT1);
        break;

    case 27: exit(0); break;
    }

    if (camRadius < 3.0f) camRadius = 3.0f;
    glutPostRedisplay();
}

void specialKeys(int key, int x, int y) {
    switch (key) {
    case GLUT_KEY_UP:
        electronSpeed += 0.2f;
        break;
    case GLUT_KEY_DOWN:
        electronSpeed -= 0.2f;
        if (electronSpeed < 0.0f) electronSpeed = 0.0f;
        break;
    }
    glutPostRedisplay();
}

void reshape(int w, int h) {
    if (h == 0) h = 1;
    glViewport(0, 0, (GLsizei)w, (GLsizei)h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, (GLfloat)w / (GLfloat)h, 1.0, 100.0);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH); 
    glutInitWindowSize(winWidth, winHeight);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Wizualizacja Modelu Atomu");

    init();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutTimerFunc(16, update, 0);

    glutMainLoop();
    return 0;
}