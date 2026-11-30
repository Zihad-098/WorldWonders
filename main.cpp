// main.cpp - World Wonders: GLUT setup, callbacks and main loop.
#include "Common.h"
#include "SceneManager.h"
#include "Input.h"

static int lastTime = 0;

static void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    drawCurrentScene();
    glutSwapBuffers();
}

static void reshape(int w, int h) {
    if (h < 1) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, WORLD_W, 0, WORLD_H);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// One shared timer: measures elapsed time, updates the active scene, requests a redraw.
static void timer(int) {
    int now = glutGet(GLUT_ELAPSED_TIME);
    int dt = now - lastTime;
    lastTime = now;
    if (dt > 100) dt = 100;      // avoid big jumps after the window is dragged
    updateCurrentScene(dt);
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutInitWindowPosition(100, 80);
    glutCreateWindow("World Wonders - Choose Your Destination");

    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_LINE_SMOOTH);
    glClearColor(0, 0, 0, 1);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMouseFunc(onMouse);
    glutPassiveMotionFunc(onPassiveMotion);
    glutKeyboardFunc(onKeyboard);
    glutSpecialFunc(onSpecialKey);

    setScene(SCENE_AIRPORT);
    lastTime = glutGet(GLUT_ELAPSED_TIME);
    glutTimerFunc(16, timer, 0);
    glutMainLoop();
    return 0;
}
