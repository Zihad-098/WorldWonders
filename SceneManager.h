// SceneManager.h - the single place that owns currentScene and scene switching.
#pragma once

// Shared state (defined once in SceneManager.cpp).
extern int   currentScene;      // 0 airport, 1 China, 2 India, 3 Jordan, 4 Italy, 5 Peru
extern bool  animationPaused;
extern float camX, camY, zoom;  // simple view control used by the destination scenes

void setScene(int scene);                 // switch scene (resets view, starts fade-in)
void drawCurrentScene();                  // camera + scene + common overlay (back button, help)
void updateCurrentScene(int dtMs);        // advance animation of the active scene
void zoomBy(float factor);
void panBy(float dx, float dy);
