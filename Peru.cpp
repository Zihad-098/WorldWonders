// Peru.cpp - Machu Picchu: terraces, stone buildings, Huayna Picchu, drifting clouds, walking llama.
#include <cmath>
#include "Peru.h"
#include "Common.h"

namespace {
    float t = 0;
    float cloudBack[4] = { 80, 300, 540, 740 };
    float mist[3]      = { 150, 450, 700 };
    float llamaX = 120, llamaDir = 1, llamaPhase = 0;

    const float farPeaks[][2] = {
        {0, 200}, {60, 300}, {110, 260}, {190, 380}, {260, 320}, {330, 420}, {420, 330},
        {480, 390}, {560, 300}, {640, 340}, {720, 280}, {800, 330}
    };
    const float huayna[][2] = {
        {480, 150}, {540, 260}, {575, 380}, {615, 478}, {650, 385}, {690, 262}, {780, 150}
    };
    const float midLeft[][2] = {
        {0, 150}, {70, 285}, {130, 350}, {220, 250}, {300, 205}, {380, 150}
    };
    const int NT = 8;                       // number of terraces

    void drawHouse(float x, float y, float w, float h) {
        setColor(150, 148, 138); drawRect(x, y, w, h);
        setColor(120, 118, 110); drawRect(x, y, w * 0.15f, h);
        setColor(40, 30, 25);    drawRect(x + w * 0.38f, y, w * 0.24f, h * 0.55f);
        setColor(175, 140, 70);  drawTri(x - 4, y + h, x + w + 4, y + h, x + w * 0.5f, y + h + h * 0.65f);
        setColor(145, 112, 52);  drawTri(x + w * 0.5f, y + h, x + w + 4, y + h, x + w * 0.5f, y + h + h * 0.65f);
    }

    void drawTemple(float cx, float y) {
        setColor(165, 163, 152); drawRect(cx - 45, y, 90, 52);
        setColor(135, 133, 124); drawRect(cx - 45, y + 26, 90, 2); drawRect(cx - 45, y + 38, 90, 2);
        setColor(40, 30, 25);
        for (int k = -1; k <= 1; ++k) {                         // three trapezoid windows
            float x = cx + k * 26;
            drawQuad(x - 8, y + 12, x + 8, y + 12, x + 5, y + 36, x - 5, y + 36);
        }
        setColor(185, 183, 172); drawRect(cx - 50, y + 52, 100, 5);
        setColor(150, 148, 138); drawRect(cx - 18, y + 57, 36, 12);   // stepped top
    }

    void drawLlama(float x, float y, float dir, float phase) {
        glPushMatrix();
        glTranslatef(x, y, 0);
        glScalef(dir * 1.2f, 1.2f, 1);
        setColor(95, 70, 55);
        for (int k = 0; k < 4; ++k) {
            float lx = (k < 2) ? -12.0f + k * 5 : 7.0f + (k - 2) * 5;
            drawLine(lx, 15, lx + sinf(phase + (k % 2) * PI_F) * 4.5f, 0, 2.5f);
        }
        setColor(232, 218, 188);
        drawEllipse(0, 24, 18, 9);                              // body
        drawLine(13, 28, 19, 46, 6);                            // neck
        drawEllipse(23, 49, 7, 4.5f);                           // head
        drawTri(20, 52, 22, 52, 21, 59); drawTri(24, 52, 26, 52, 25, 59);   // ears
        drawCircle(-18, 26, 4, 10);                             // tail
        setColor(190, 70, 70); drawRect(-4, 28, 10, 5);         // woven blanket
        glPopMatrix();
    }
}

void drawPeru() {
    drawRectGrad(0, 0, WORLD_W, WORLD_H, 205, 228, 245, 90, 160, 228);
    setColor(255, 250, 215, 100); drawCircle(110, 520, 55);
    setColor(255, 252, 230);      drawCircle(110, 520, 28);

    for (int i = 0; i < 4; ++i) drawCloud(cloudBack[i], 520 - (i % 2) * 40, 1.2f + 0.2f * (i % 3), 200);

    // layered mountains
    setColor(140, 160, 188); drawProfileY(farPeaks, 12, 0);
    setColor(255, 255, 255, 130);                                // snow caps
    drawTri(172, 355, 190, 380, 208, 355); drawTri(312, 395, 330, 420, 348, 395); drawTri(542, 276, 560, 300, 578, 276);
    for (int i = 0; i < 3; ++i) drawCloud(mist[i], 300 + i * 18, 1.6f, 150);   // low mist
    setColor(80, 125, 85);   drawProfileY(midLeft, 6, 0);
    setColor(62, 98, 70);    drawProfileY(huayna, 7, 0);
    setColor(45, 75, 55, 120);
    drawLine(615, 478, 600, 300, 2); drawLine(615, 478, 640, 320, 2); drawLine(575, 380, 585, 260, 2);

    // hill under the terraces
    setColor(70, 120, 60);
    drawQuad(0, 0, 800, 0, 640, 262, 160, 262);
    drawTri(0, 0, 160, 262, 0, 160); drawTri(800, 0, 640, 262, 800, 160);

    // terraces (far to near)
    for (int i = NT - 1; i >= 0; --i) {
        float y = 20 + i * 28, x0 = 10 + i * 28, w = WORLD_W - 2 * x0;
        setColor(150, 150, 140); drawRect(x0, y, w, 13);
        setColor(118, 118, 110); drawRect(x0, y, w, 2);
        setColor(112, 172, 72);  drawRect(x0, y + 13, w, 15);
        setColor(92, 150, 60);   drawRect(x0, y + 24, w, 4);
    }
    // stairway up the middle
    for (int i = 0; i < NT; ++i) {
        float y = 20 + i * 28;
        setColor(192, 188, 172); drawRect(388, y, 24, 28);
        setColor(150, 146, 132);
        for (int s = 0; s < 4; ++s) drawLine(388, y + 3 + s * 7.0f, 412, y + 3 + s * 7.0f, 1);
    }
    // plateau with ruins
    float yP = 20 + NT * 28;     // 244
    setColor(110, 170, 70); drawRect(234, yP, 332, 8);
    drawHouse(250, yP + 8, 34, 28); drawHouse(292, yP + 8, 30, 24); drawHouse(330, yP + 8, 28, 22);
    drawTemple(400, yP + 8);
    drawHouse(450, yP + 8, 30, 24); drawHouse(490, yP + 8, 34, 28); drawHouse(528, yP + 8, 26, 20);

    // llama on a terrace
    drawLlama(llamaX, 20 + 2 * 28 + 13, llamaDir, llamaPhase);

    // foreground grass tufts
    setColor(70, 125, 55);
    for (int i = 0; i < 12; ++i) drawTri(i * 70.0f + 5, 0, i * 70.0f + 12, 18 + (i % 3) * 6, i * 70.0f + 19, 0);
}

void updatePeru(int value) {
    float dt = value / 1000.0f;
    t += dt;
    for (int i = 0; i < 4; ++i) { cloudBack[i] += (6.0f + i * 2.0f) * dt; if (cloudBack[i] > 920) cloudBack[i] = -120; }
    for (int i = 0; i < 3; ++i) { mist[i]      += (11.0f + i * 3.0f) * dt; if (mist[i] > 960) mist[i] = -160; }
    llamaX += llamaDir * 35.0f * dt;
    llamaPhase += 6.0f * dt;
    if (llamaX > 700) { llamaX = 700; llamaDir = -1; }
    if (llamaX < 100) { llamaX = 100; llamaDir = 1; }
}
