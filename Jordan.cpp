// Jordan.cpp - Petra: rock-cut Treasury in a red canyon, shifting sunlight/shadow, camel walking along the path.
#include <cmath>
#include "Jordan.h"
#include "Common.h"

namespace {
    float t = 0;
    float camelX = -80, camelPhase = 0;

    // Left canyon wall edge, sorted by y (x = inner edge). The right wall mirrors it.
    const float leftEdge[][2] = {
        {255, 0}, {300, 60}, {255, 110}, {280, 180}, {240, 260}, {262, 340},
        {225, 400}, {245, 470}, {205, 520}, {215, 600}
    };
    const int NE = sizeof(leftEdge) / sizeof(leftEdge[0]);
    const float backTop[][2] = {
        {150, 470}, {210, 500}, {300, 480}, {380, 512}, {470, 490}, {560, 506}, {650, 470}
    };

    void rose()  { setColor(222, 158, 140); }
    void roseD() { setColor(176, 104, 92); }

    void drawColumn(float x, float yb, float yt) {
        rose();  drawRect(x - 8, yb, 16, yt - yb);
        roseD(); drawRect(x - 8, yb, 4, yt - yb);
        rose();  drawRect(x - 11, yt - 8, 22, 8); drawRect(x - 11, yb, 22, 6);
    }

    void drawTreasury() {
        // recessed face and steps
        setColor(200, 125, 108); drawRect(285, 95, 230, 300);
        setColor(186, 140, 118); drawRect(292, 95, 216, 6); drawRect(300, 101, 200, 6);
        // lower story
        roseD(); drawRect(297, 107, 206, 143);
        float colX[6] = { 305, 343, 381, 419, 457, 495 };
        for (int i = 0; i < 6; ++i) drawColumn(colX[i], 107, 250);
        setColor(60, 35, 30);    drawArch(400, 107, 24, 92);
        setColor(95, 55, 48);    drawArch(362, 150, 14, 40); drawArch(438, 150, 14, 40);
        rose();  drawRect(293, 250, 214, 16);
        roseD(); drawRect(293, 250, 214, 3);
        // broken pediment halves
        rose();  drawTri(293, 266, 375, 266, 375, 302); drawTri(507, 266, 425, 266, 425, 302);
        roseD(); drawTri(305, 266, 366, 266, 366, 292); drawTri(495, 266, 434, 266, 434, 292);
        // upper story: side blocks and tholos
        rose();  drawRect(322, 302, 46, 40); drawRect(432, 302, 46, 40);
        roseD(); drawArch(345, 306, 16, 28); drawArch(455, 306, 16, 28);
        rose();  drawTri(322, 342, 368, 342, 368, 358); drawTri(478, 342, 432, 342, 432, 358);
        rose();  drawRect(375, 266, 50, 74);
        roseD(); drawRect(375, 266, 5, 74); drawRect(420, 266, 5, 74);
        setColor(60, 35, 30); drawArch(400, 276, 16, 40);
        rose();  drawRect(368, 340, 64, 8);
        drawTri(372, 348, 428, 348, 400, 398);
        roseD(); drawTri(400, 348, 428, 348, 400, 398);
        rose();  drawCircle(400, 404, 6);
    }

    void drawCamel(float x, float y, float s, float phase) {
        glPushMatrix();
        glTranslatef(x, y, 0);
        glScalef(s, s, 1);
        setColor(80, 52, 34);
        drawEllipse(0, 30, 27, 12);                         // body
        drawEllipse(-4, 44, 9, 10);                         // hump
        drawLine(22, 34, 36, 56, 7);                        // neck
        drawEllipse(41, 58, 9, 5);                          // head
        drawLine(-26, 32, -31, 18, 2.5f);                   // tail
        for (int k = 0; k < 4; ++k) {                       // legs
            float lx = (k < 2) ? -17.0f + k * 7 : 10.0f + (k - 2) * 7;
            float sw = sinf(phase + (k % 2) * PI_F) * 6.0f;
            drawLine(lx, 22, lx + sw, 0, 3.5f);
        }
        setColor(40, 60, 120);                              // rider
        drawRect(-8, 52, 8, 12);
        setColor(200, 160, 120); drawCircle(-4, 70, 4.5f, 12);
        setColor(240, 240, 240); drawRect(-8, 73, 9, 3);
        glPopMatrix();
    }
}

void drawJordan() {
    drawRectGrad(0, 0, WORLD_W, WORLD_H, 245, 215, 160, 110, 170, 228);

    // back rock face
    setColor(196, 118, 100); drawRect(150, 90, 500, 380);
    drawProfileY(backTop, 7, 470);
    setColor(0, 0, 0, 25);   drawRect(150, 90, 500, 120);

    // sandy ground
    drawRectGrad(0, 0, WORLD_W, 95, 205, 160, 100, 225, 185, 125);
    setColor(238, 205, 150);
    drawQuad(330, 95, 470, 95, 640, 0, 160, 0);

    drawTreasury();

    // canyon walls
    float rightEdge[16][2];
    for (int i = 0; i < NE; ++i) { rightEdge[i][0] = 800 - leftEdge[i][0]; rightEdge[i][1] = leftEdge[i][1]; }
    setColor(178, 98, 78);   drawProfileX(leftEdge, NE, 0);
    setColor(168, 90, 72);   drawProfileX(rightEdge, NE, 800);
    // strata
    for (int k = 0; k < 15; ++k) {
        float y = 20 + k * 40;
        setColor(120, 60, 50, 70);
        glLineWidth(2);
        glBegin(GL_LINE_STRIP);
        for (float x = 0; x <= 195; x += 15) glVertex2f(x, y + 6 * sinf(x * 0.05f + k));
        glEnd();
        glBegin(GL_LINE_STRIP);
        for (float x = 605; x <= 800; x += 15) glVertex2f(x, y + 6 * sinf(x * 0.05f + k * 1.7f));
        glEnd();
        glLineWidth(1);
    }
    setColor(225, 150, 110, 60);                           // lit edges
    for (int i = 0; i + 1 < NE; ++i) drawLine(leftEdge[i][0], leftEdge[i][1], leftEdge[i + 1][0], leftEdge[i + 1][1], 3);

    // rocks in the foreground
    setColor(150, 85, 65); drawEllipse(60, 10, 70, 22); drawEllipse(745, 8, 80, 24);

    // camel and rider
    drawCamel(camelX, 42, 1.3f, camelPhase);

    // sunlight tint and a moving cliff shadow
    float s = 0.5f * (sinf(t * 0.3f) + 1.0f);
    setColor(255, (int)lerpf(120, 200, s), (int)lerpf(60, 140, s), (int)lerpf(70, 20, s));
    drawRect(0, 0, WORLD_W, WORLD_H);
    float e = lerpf(250, 560, s);
    setColor(40, 10, 20, 70);
    drawQuad(0, 0, e, 0, e + 50, 500, 0, 500);
}

void updateJordan(int value) {
    float dt = value / 1000.0f;
    t += dt;
    camelX += 45.0f * dt;
    camelPhase += 7.0f * dt;
    if (camelX > 900) camelX = -120;
}
