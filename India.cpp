// India.cpp - The Taj Mahal: symmetrical marble tomb, four minarets, reflecting pool with ripples and fountains.
#include <cmath>
#include "India.h"
#include "Common.h"

namespace {
    float t = 0;
    const float POOL_TOP = 188, POOL_BOT = 20;

    float poolLeft(float y)  { float u = (POOL_TOP - y) / (POOL_TOP - POOL_BOT); return 365 - 145 * u; }
    float poolRight(float y) { float u = (POOL_TOP - y) / (POOL_TOP - POOL_BOT); return 435 + 145 * u; }

    void marble()  { setColor(242, 238, 228); }
    void shade()   { setColor(212, 206, 195); }

    void drawMinaret(float x, float h) {
        const float yb = 250;
        shade();  drawRect(x - 13, yb, 26, 14);                       // plinth
        marble(); drawRect(x - 7, yb + 14, 14, h);
        shade();  drawRect(x - 7, yb + 14, 3, h);
        for (int k = 1; k <= 3; ++k) { setColor(205, 198, 185); drawRect(x - 10, yb + 14 + h * k / 4.0f, 20, 3); }
        marble(); drawRect(x - 11, yb + 14 + h, 22, 4);               // gallery
        drawHalfEllipse(x, yb + 18 + h, 9, 12);                       // cap dome
        setColor(225, 195, 90); drawTri(x - 1.5f, yb + 29 + h, x + 1.5f, yb + 29 + h, x, yb + 42 + h);
    }

    void drawChhatri(float x, float y, float r) {
        marble(); drawRect(x - r + 1, y, 2, r * 1.6f); drawRect(x + r - 3, y, 2, r * 1.6f);
        drawHalfEllipse(x, y + r * 1.6f, r, r * 1.3f);
    }

    void drawCypress(float x, float yBase) {
        setColor(85, 60, 35);  drawRect(x - 3, yBase, 6, 14);
        setColor(35, 95, 45);  drawEllipse(x, yBase + 62, 17, 56);
        setColor(50, 115, 55); drawEllipse(x - 4, yBase + 66, 9, 44);
    }
}

void drawIndia() {
    drawRectGrad(0, 0, WORLD_W, WORLD_H, 205, 228, 245, 95, 165, 228);
    setColor(255, 250, 220, 120); drawCircle(660, 505, 62);
    setColor(255, 252, 235);      drawCircle(660, 505, 32);

    // lawn and backdrop trees
    drawRectGrad(0, 0, WORLD_W, 252, 85, 140, 60, 120, 175, 85);
    for (int i = 0; i < 18; ++i) { setColor(62, 112, 66); drawEllipse(i * 48.0f - 5, 262, 34, 22 + (i % 3) * 6); }

    // platform
    setColor(222, 217, 207); drawRect(140, 196, 520, 9);
    marble();                drawRect(150, 205, 500, 45);
    setColor(205, 200, 190); drawRect(150, 205, 500, 7);

    // minarets (behind the wings), outer pair taller
    drawMinaret(195, 165); drawMinaret(605, 165);
    drawMinaret(238, 148); drawMinaret(562, 148);

    // side wings
    marble(); drawRect(250, 250, 300, 50);
    for (int s = 0; s < 2; ++s) {
        float xs[2] = { s ? 485.0f : 275.0f, s ? 525.0f : 315.0f };
        for (int k = 0; k < 2; ++k) {
            setColor(150, 160, 190); drawArch(xs[k], 258, 26, 34);
            setColor(95, 108, 150);  drawArch(xs[k], 258, 16, 22);
        }
        drawChhatri(s ? 515.0f : 285.0f, 300, 9);
    }

    // main block with central iwan
    marble(); drawRect(320, 250, 160, 100);
    shade();  drawRect(320, 250, 8, 100); drawRect(472, 250, 8, 100);
    setColor(150, 160, 190); drawArch(400, 252, 56, 86);
    setColor(85, 98, 145);   drawArch(400, 252, 38, 62);
    setColor(150, 160, 190); drawArch(350, 262, 24, 40); drawArch(450, 262, 24, 40);
    setColor(95, 108, 150);  drawArch(350, 262, 14, 26); drawArch(450, 262, 14, 26);
    setColor(150, 160, 190); drawArch(350, 310, 18, 26); drawArch(450, 310, 18, 26);

    // dome
    marble(); drawRect(362, 350, 76, 26);
    shade();  drawRect(362, 372, 76, 5);
    marble(); drawEllipse(400, 384, 50, 17);
    drawHalfEllipse(400, 384, 46, 64);
    setColor(255, 255, 255, 120); drawHalfEllipse(392, 386, 30, 54, 20);
    shade();  drawRect(398, 449, 4, 6);
    setColor(225, 195, 90); drawCircle(400, 458, 4); drawTri(397, 460, 403, 460, 400, 486);
    drawChhatri(334, 350, 8); drawChhatri(352, 350, 7); drawChhatri(448, 350, 7); drawChhatri(466, 350, 8);

    // cypress trees
    drawCypress(70, 120); drawCypress(730, 120); drawCypress(130, 175); drawCypress(670, 175);

    // garden paths and pool
    setColor(225, 205, 160);
    drawQuad(poolLeft(POOL_TOP) - 14, POOL_TOP + 8, poolRight(POOL_TOP) + 14, POOL_TOP + 8, poolRight(POOL_BOT) + 16, 0, poolLeft(POOL_BOT) - 16, 0);
    setColor(80, 160, 212);
    drawQuad(poolLeft(POOL_TOP), POOL_TOP, poolRight(POOL_TOP), POOL_TOP, poolRight(POOL_BOT), POOL_BOT, poolLeft(POOL_BOT), POOL_BOT);
    setColor(150, 205, 235, 120);
    drawQuad(poolLeft(POOL_TOP), POOL_TOP, poolRight(POOL_TOP), POOL_TOP, poolRight(150) , 150, poolLeft(150), 150);

    // reflection of the dome and body, gently wobbling
    setColor(255, 255, 255, 80);
    drawRect(372 + 2 * sinf(t * 2.0f), 150, 56, 38);
    drawEllipse(400 + 2 * sinf(t * 2.3f), 138, 36, 44);
    drawRect(398, 90, 4, 12);

    // ripples
    setColor(255, 255, 255, 120);
    glLineWidth(1.5f);
    for (int k = 0; k < 9; ++k) {
        float y = 30 + k * 17;
        glBegin(GL_LINE_STRIP);
        for (float x = poolLeft(y) + 6; x <= poolRight(y) - 6; x += 8)
            glVertex2f(x, y + 2.0f * sinf(x * 0.09f + t * 2.2f + k * 1.3f));
        glEnd();
    }
    glLineWidth(1.0f);

    // sparkles
    for (int i = 0; i < 16; ++i) {
        float h1 = fabsf(fmodf(sinf(i * 78.233f) * 43758.5453f, 1.0f));
        float h2 = fabsf(fmodf(sinf(i * 12.989f) * 23421.631f, 1.0f));
        float y = 35 + h1 * 140;
        float cx = 0.5f * (poolLeft(y) + poolRight(y));
        float x = cx + (h2 - 0.5f) * (poolRight(y) - poolLeft(y)) * 0.85f;
        float s = sinf(t * 3.0f + i * 2.1f); if (s < 0) s = 0;
        setColor(255, 255, 255, (int)(230 * s));
        drawCircle(x, y, 1.0f + 2.5f * s, 8);
    }

    // fountain jets down the centre of the pool
    const float fy[3] = { 165, 110, 55 };
    for (int f = 0; f < 3; ++f) {
        setColor(200, 230, 250);
        drawRect(398, fy[f] - 3, 4, 5);
        for (int j = 0; j < 8; ++j) {
            float p = fmodf(t * 0.7f + j / 8.0f, 1.0f);
            float side = (j % 2) ? 1.0f : -1.0f;
            float dx = side * p * (10 + (j % 3) * 4);
            float dy = 4 * p * (1 - p) * (24 + (j % 3) * 6);
            setColor(230, 245, 255, 220);
            drawCircle(400 + dx, fy[f] + dy, 1.8f, 8);
        }
    }

    // low hedges at lower corners
    setColor(60, 110, 55); drawEllipse(40, 20, 60, 22); drawEllipse(760, 20, 60, 22);
}

void updateIndia(int value) { t += value / 1000.0f; }
