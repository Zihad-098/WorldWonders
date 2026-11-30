// China.cpp - The Great Wall: stepped wall on a ridge, towers, merlons, drifting clouds, waving flags.
#include "China.h"
#include "Common.h"

namespace {
    float t = 0;
    const int NC = 6;
    float cloudX[NC] = { 60, 230, 400, 560, 700, 840 };
    const float cloudY[NC] = { 500, 545, 470, 525, 490, 555 };
    const float cloudS[NC] = { 1.2f, 0.9f, 1.4f, 1.0f, 1.1f, 0.8f };
    const float cloudV[NC] = { 14, 9, 18, 11, 16, 8 };     // pixels / second

    // Wall path along the ridge (x, y of the wall top).
    const float wall[][2] = {
        {-20, 225}, {70, 255}, {160, 300}, {230, 290}, {300, 335}, {380, 372},
        {450, 352}, {520, 400}, {600, 380}, {680, 425}, {760, 405}, {830, 435}
    };
    const int NW = sizeof(wall) / sizeof(wall[0]);
    const int towers[] = { 2, 4, 6, 8, 10 };
    const int flagTowers[] = { 4, 8 };

    void drawTower(float x, float yTop) {
        setColor(150, 128, 100); drawRect(x - 14, yTop - 52, 28, 52);
        setColor(125, 105, 80);  drawRect(x - 14, yTop - 52, 5, 52);
        setColor(180, 158, 125); drawRect(x - 17, yTop - 6, 34, 6);
        for (int i = 0; i < 4; ++i) drawRect(x - 17 + i * 9.5f, yTop, 7, 8);
        setColor(60, 40, 30);    drawArch(x, yTop - 40, 9, 18);
        drawRect(x - 3, yTop - 22, 6, 6);
    }
}

void drawChina() {
    drawRectGrad(0, 0, WORLD_W, WORLD_H, 250, 232, 180, 110, 172, 232);
    setColor(255, 240, 170, 70);  drawCircle(120, 505, 75);
    setColor(255, 245, 190);      drawCircle(120, 505, 38);

    for (int i = 0; i < NC; ++i) drawCloud(cloudX[i], cloudY[i], cloudS[i]);

    drawHillLayer(410, 45, 0.012f, 1.0f, 150, 185, 195);       // far blue hills
    drawHillLayer(350, 40, 0.018f, 2.5f, 118, 165, 130);

    // ridge that carries the wall
    float ridge[16][2];
    for (int i = 0; i < NW; ++i) { ridge[i][0] = wall[i][0]; ridge[i][1] = wall[i][1] - 10; }
    setColor(88, 135, 62);
    drawProfileY(ridge, NW, 0);
    setColor(70, 115, 52);
    for (int i = 0; i < NW; ++i) ridge[i][1] -= 70;
    drawProfileY(ridge, NW, 0);

    // wall body
    for (int i = 0; i + 1 < NW; ++i) {
        float x0 = wall[i][0], y0 = wall[i][1], x1 = wall[i + 1][0], y1 = wall[i + 1][1];
        setColor(168, 148, 118); drawQuad(x0, y0 - 4, x1, y1 - 4, x1, y1 - 18, x0, y0 - 18);
        setColor(200, 180, 148); drawQuad(x0, y0, x1, y1, x1, y1 - 4, x0, y0 - 4);
        setColor(135, 115, 90);  drawQuad(x0, y0 - 18, x1, y1 - 18, x1, y1 - 21, x0, y0 - 21);
        // crenellations
        setColor(185, 165, 132);
        float len = x1 - x0;
        for (float d = 0; d < len; d += 12) {
            float y = lerpf(y0, y1, d / len);
            drawRect(x0 + d, y, 6, 6);
        }
    }
    for (int k = 0; k < 5; ++k) drawTower(wall[towers[k]][0], wall[towers[k]][1] + 32);

    // flags on two towers
    static const int red[3] = { 200, 30, 30 };
    for (int k = 0; k < 2; ++k) {
        float fx = wall[flagTowers[k]][0], fy = wall[flagTowers[k]][1] + 32 + 8;
        setColor(70, 50, 30); drawLine(fx, fy, fx, fy + 36, 2);
        drawWavingFlag(fx, fy + 36, 26, 15, t + k, red, red, red);
        setColor(255, 220, 40); drawCircle(fx + 6, fy + 29, 2.5f, 8);
    }

    // foreground hills and trees
    drawHillLayer(85, 30, 0.015f, 0.0f, 70, 120, 55);
    drawRoundTree(120, 62, 1.2f); drawRoundTree(310, 70, 1.0f); drawRoundTree(560, 58, 1.3f); drawRoundTree(730, 72, 1.0f);
    drawHillLayer(30, 25, 0.02f, 2.0f, 52, 98, 45);
}

void updateChina(int value) {
    float dt = value / 1000.0f;
    t += dt;
    for (int i = 0; i < NC; ++i) {
        cloudX[i] += cloudV[i] * dt;
        if (cloudX[i] > 900) cloudX[i] = -120;
    }
}
