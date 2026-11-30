// Input.cpp - mouse / keyboard handling and button hit-tests.
#include <cstdlib>
#include "Input.h"
#include "Common.h"
#include "SceneManager.h"
#include "Airport.h"

// Window pixels (origin top-left) -> drawing coordinates (800x600, origin bottom-left).
static void toWorld(int mx, int my, float& x, float& y) {
    int w = glutGet(GLUT_WINDOW_WIDTH);
    int h = glutGet(GLUT_WINDOW_HEIGHT);
    if (w < 1) w = 1;
    if (h < 1) h = 1;
    x = mx * WORLD_W / w;
    y = (h - my) * WORLD_H / h;
}

void onMouse(int button, int state, int mx, int my) {
    if (button != GLUT_LEFT_BUTTON || state != GLUT_DOWN) return;
    float x, y;
    toWorld(mx, my, x, y);
    if (currentScene == SCENE_AIRPORT) {
        int b = airportButtonAt(x, y);
        if (b >= 0) setScene(b + 1);
    } else if (backButtonHit(x, y)) {
        setScene(SCENE_AIRPORT);
    }
    glutPostRedisplay();
}

void onPassiveMotion(int mx, int my) {
    float x, y;
    toWorld(mx, my, x, y);
    if (currentScene == SCENE_AIRPORT) airportHover(x, y);
    else backHover = backButtonHit(x, y);
    glutPostRedisplay();
}

void onKeyboard(unsigned char key, int, int) {
    switch (key) {
        case 27:  std::exit(0); break;                       // Esc
        case '1': case '2': case '3': case '4': case '5':
            setScene(key - '0'); break;
        case 'a': case 'A': setScene(SCENE_AIRPORT); break;
        case ' ': animationPaused = !animationPaused; break;
        case '+': case '=': zoomBy(1.1f); break;
        case '-': case '_': zoomBy(1.0f / 1.1f); break;
        default: break;
    }
    glutPostRedisplay();
}

void onSpecialKey(int key, int, int) {
    const float step = 30.0f;
    switch (key) {
        case GLUT_KEY_LEFT:  panBy( step, 0); break;   // view moves left = scene shifts right
        case GLUT_KEY_RIGHT: panBy(-step, 0); break;
        case GLUT_KEY_UP:    panBy(0, -step); break;
        case GLUT_KEY_DOWN:  panBy(0,  step); break;
        default: break;
    }
    glutPostRedisplay();
}
