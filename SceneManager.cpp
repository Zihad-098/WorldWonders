// SceneManager.cpp - scene switching and common dispatch.
#include "SceneManager.h"
#include "Common.h"
#include "Airport.h"
#include "China.h"
#include "India.h"
#include "Jordan.h"
#include "Italy.h"
#include "Peru.h"

int   currentScene   = 0;
bool  animationPaused = false;
float camX = 0, camY = 0, zoom = 1.0f;

static float fade = 0.0f;   // 1 -> 0 black fade-in after each scene change

static const char* sceneTitles[6] = {
    "World Wonders",
    "China - The Great Wall",
    "India - The Taj Mahal",
    "Jordan - Petra, The Treasury",
    "Italy - The Colosseum",
    "Peru - Machu Picchu"
};

static void clampCamera() {
    float maxX = (zoom - 1.0f) * WORLD_W * 0.5f;
    float maxY = (zoom - 1.0f) * WORLD_H * 0.5f;
    camX = clampf(camX, -maxX, maxX);
    camY = clampf(camY, -maxY, maxY);
}

void setScene(int scene) {
    if (scene < 0 || scene > 5) return;
    currentScene = scene;
    camX = camY = 0.0f;
    zoom = 1.0f;
    backHover = false;
    fade = 1.0f;
}

void zoomBy(float factor) {
    if (currentScene == 0) return;
    zoom = clampf(zoom * factor, 1.0f, 2.5f);
    clampCamera();
}

void panBy(float dx, float dy) {
    if (currentScene == 0) return;
    camX += dx; camY += dy;
    clampCamera();
}

void drawCurrentScene() {
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glPushMatrix();
    if (currentScene != 0) {
        glTranslatef(WORLD_W * 0.5f + camX, WORLD_H * 0.5f + camY, 0);
        glScalef(zoom, zoom, 1);
        glTranslatef(-WORLD_W * 0.5f, -WORLD_H * 0.5f, 0);
    }
    switch (currentScene) {
        case SCENE_AIRPORT: drawAirport(); break;
        case SCENE_CHINA:   drawChina();   break;
        case SCENE_INDIA:   drawIndia();   break;
        case SCENE_JORDAN:  drawJordan();  break;
        case SCENE_ITALY:   drawItaly();   break;
        case SCENE_PERU:    drawPeru();    break;
    }
    glPopMatrix();

    // ---- overlay (never zoomed) ----
    if (currentScene != 0) {
        drawBackButton();
        setColor(0, 0, 0, 120);
        float w = textWidth(sceneTitles[currentScene], GLUT_BITMAP_HELVETICA_18) + 24;
        drawRect(WORLD_W * 0.5f - w * 0.5f, WORLD_H - 36, w, 28);
        setColor(255, 255, 255);
        drawTextCentered(WORLD_W * 0.5f, WORLD_H - 29, sceneTitles[currentScene], GLUT_BITMAP_HELVETICA_18);
    }
    drawHelpLine(currentScene == 0);
    if (animationPaused) drawPausedBadge();
    if (fade > 0.0f) {
        setColor(0, 0, 0, (int)(fade * 255));
        drawRect(0, 0, WORLD_W, WORLD_H);
    }
}

void updateCurrentScene(int dtMs) {
    if (fade > 0.0f) { fade -= dtMs / 400.0f; if (fade < 0.0f) fade = 0.0f; }
    if (animationPaused) return;
    switch (currentScene) {
        case SCENE_AIRPORT: updateAirport(dtMs); break;
        case SCENE_CHINA:   updateChina(dtMs);   break;
        case SCENE_INDIA:   updateIndia(dtMs);   break;
        case SCENE_JORDAN:  updateJordan(dtMs);  break;
        case SCENE_ITALY:   updateItaly(dtMs);   break;
        case SCENE_PERU:    updatePeru(dtMs);    break;
    }
}
