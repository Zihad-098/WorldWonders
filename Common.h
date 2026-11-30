// Common.h - shared includes, constants and drawing helpers for World Wonders.
// Drawing coordinate system: orthographic 800 x 600, origin at bottom-left.
#pragma once

#ifdef _WIN32
  #ifndef NOMINMAX
    #define NOMINMAX
  #endif
  #include <windows.h>
#endif

// Works with OpenGLUT, freeglut or classic GLUT (whichever is installed).
#if defined(__has_include)
  #if __has_include(<GL/openglut.h>)
    #include <GL/openglut.h>
  #elif __has_include(<GL/freeglut.h>)
    #include <GL/freeglut.h>
  #else
    #include <GL/glut.h>
  #endif
#else
  #include <GL/glut.h>
#endif
#include <GL/glu.h>
#include <cmath>

const float WORLD_W = 800.0f;
const float WORLD_H = 600.0f;
const float PI_F    = 3.14159265f;

enum SceneId { SCENE_AIRPORT = 0, SCENE_CHINA, SCENE_INDIA, SCENE_JORDAN, SCENE_ITALY, SCENE_PERU };

// ---- basic helpers -------------------------------------------------------
float lerpf(float a, float b, float t);
float clampf(float v, float lo, float hi);

// ---- primitives (all use the colour set by setColor) ----------------------
void setColor(int r, int g, int b, int a = 255);
void drawRect(float x, float y, float w, float h);
void drawRectGrad(float x, float y, float w, float h,
                  int r1, int g1, int b1,   // bottom colour
                  int r2, int g2, int b2);  // top colour
void drawTri(float x1, float y1, float x2, float y2, float x3, float y3);
void drawQuad(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4);
void drawCircle(float cx, float cy, float r, int seg = 32);
void drawEllipse(float cx, float cy, float rx, float ry, int seg = 40);
void drawHalfEllipse(float cx, float cy, float rx, float ry, int seg = 24); // upper half
void drawEllipseOutline(float cx, float cy, float rx, float ry, float width = 1.0f, int seg = 48);
void drawLine(float x1, float y1, float x2, float y2, float width = 1.0f);
void drawArch(float cx, float yBase, float w, float h);   // rectangle with round top

// Filled area under a height profile (points sorted by x) down to yBase.
void drawProfileY(const float (*pts)[2], int n, float yBase);
// Filled area between an edge (points sorted by y) and the vertical line x = xBase.
void drawProfileX(const float (*pts)[2], int n, float xBase);
// Rolling hills filling the bottom of the screen up to a sine-based skyline.
void drawHillLayer(float base, float amp, float freq, float phase, int r, int g, int b);

// ---- reusable scenery -----------------------------------------------------
void drawCloud(float x, float y, float s, int alpha = 230);
void drawRoundTree(float x, float y, float s);
// Waving flag made of three vertical bands.
void drawWavingFlag(float x, float yTop, float w, float h, float t,
                    const int* c0, const int* c1, const int* c2);

// ---- text and UI ----------------------------------------------------------
void  drawText(float x, float y, const char* s, void* font = GLUT_BITMAP_HELVETICA_18);
void  drawTextCentered(float cx, float y, const char* s, void* font = GLUT_BITMAP_HELVETICA_18);
float textWidth(const char* s, void* font = GLUT_BITMAP_HELVETICA_18);
void  drawButton(float x, float y, float w, float h, const char* label, bool hover,
                 int r, int g, int b);

extern bool backHover;                 // mouse is over the Back button
void drawBackButton();
bool backButtonHit(float x, float y);
void drawHelpLine(bool airport);
void drawPausedBadge();
