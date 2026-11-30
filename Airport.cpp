// Airport.cpp - airport home screen: terminal, runway, plane, departure board, globe, 5 buttons.
#include <cstdio>
#include "Airport.h"
#include "Common.h"

namespace {
    float t = 0, planeX = -150, skyPlaneX = 900, cloudA = 120, cloudB = 520;
    int hoverButton = -1;

    const float BX0 = 26, BY = 170, BW = 140, BH = 46, BGAP = 12;
    const char* names[5] = { "China", "India", "Jordan", "Italy", "Peru" };
    const int   bcol[5][3] = { {190, 35, 35}, {225, 125, 25}, {170, 95, 50}, {35, 130, 70}, {30, 125, 140} };

    void buttonRect(int i, float& x, float& y, float& w, float& h) {
        x = BX0 + i * (BW + BGAP); y = BY; w = BW; h = BH;
    }

    void drawPlane(float x, float y, float s, bool facingRight) {
        glPushMatrix();
        glTranslatef(x, y, 0);
        glScalef(facingRight ? s : -s, s, 1);
        setColor(170, 175, 185);                       // far wing
        drawQuad(-2, 4, 22, 4, -6, 24, -26, 24);
        setColor(235, 238, 242);                       // fuselage
        drawEllipse(0, 0, 62, 11);
        drawTri(52, 5, 66, -2, 52, -9);                // nose blend
        setColor(200, 35, 35);                         // tail fin + stripe
        drawQuad(-62, 4, -42, 4, -50, 36, -64, 36);
        setColor(40, 80, 160);
        drawRect(-50, -4, 100, 3);
        setColor(70, 120, 190);                        // cockpit + windows
        drawQuad(40, 2, 55, 2, 50, 7, 40, 8);
        for (int i = 0; i < 9; ++i) drawCircle(-38 + i * 8.5f, 3, 2.2f, 10);
        setColor(150, 155, 165);                       // near wing + engine
        drawQuad(-4, -2, 22, -2, -10, -26, -34, -26);
        setColor(110, 115, 125);
        drawEllipse(4, -15, 10, 4);
        glPopMatrix();
    }

    void drawGlobe(float cx, float cy, float r) {
        setColor(40, 100, 180);  drawCircle(cx, cy, r);
        setColor(70, 160, 85);                          // continents
        drawEllipse(cx - 14, cy + 10, 14, 10);
        drawEllipse(cx + 15, cy - 4, 10, 17);
        drawEllipse(cx - 8, cy + 30, 9, 6);
        drawEllipse(cx + 22, cy - 28, 8, 6);
        setColor(255, 255, 255, 120);
        for (int k = 0; k < 3; ++k)                     // rotating meridians
            drawEllipseOutline(cx, cy, r * fabsf(cosf(t * 0.6f + k * PI_F / 3)), r, 1.0f);
        drawEllipseOutline(cx, cy, r, r * 0.35f, 1.0f); // equator
        setColor(235, 245, 255, 110); drawCircle(cx - r * 0.35f, cy + r * 0.4f, r * 0.2f, 16); // shine
        setColor(20, 30, 50);
        drawEllipseOutline(cx, cy, r, r, 3.0f);
        drawRect(cx - 4, cy - r - 9, 8, 9);
        drawRect(cx - 17, cy - r - 14, 34, 5);
    }

    void drawDepartureBoard() {
        setColor(20, 25, 35);   drawRect(15, 440, 250, 105);
        setColor(90, 95, 105);  glLineWidth(3);
        glBegin(GL_LINE_LOOP); glVertex2f(15, 440); glVertex2f(265, 440); glVertex2f(265, 545); glVertex2f(15, 545); glEnd();
        glLineWidth(1);
        setColor(255, 200, 40); drawText(24, 528, "DEPARTURES", GLUT_BITMAP_HELVETICA_12);
        const char* codes[5]  = { "PEK", "DEL", "AMM", "FCO", "LIM" };
        const char* cities[5] = { "Beijing", "Delhi", "Amman", "Rome", "Lima" };
        const char* times[5]  = { "09:10", "10:25", "11:40", "13:05", "14:30" };
        int boarding = ((int)t) % 5;
        for (int i = 0; i < 5; ++i) {
            float y = 508 - i * 16;
            setColor(235, 235, 235); drawText(24, y, codes[i], GLUT_BITMAP_HELVETICA_12);
            drawText(62, y, cities[i], GLUT_BITMAP_HELVETICA_12);
            drawText(150, y, times[i], GLUT_BITMAP_HELVETICA_12);
            if (i == boarding) { setColor(80, 230, 110); drawText(192, y, "BOARDING", GLUT_BITMAP_HELVETICA_12); }
            else               { setColor(255, 200, 40); drawText(192, y, "ON TIME",  GLUT_BITMAP_HELVETICA_12); }
        }
    }

    void drawTerminal() {
        // control tower
        setColor(150, 155, 165); drawRect(665, 230, 28, 190);
        setColor(110, 170, 210); drawRect(653, 420, 52, 28);
        setColor(60, 70, 85);    drawRect(648, 448, 62, 6);
        drawLine(679, 454, 679, 480, 2);
        setColor(230, 40, 40);   drawCircle(679, 482, 3);
        // roof, body
        setColor(70, 80, 95);    drawRect(135, 400, 530, 22);
        setColor(225, 228, 232); drawRect(150, 230, 500, 170);
        // upper glass band
        setColor(110, 170, 210); drawRect(150, 340, 500, 52);
        setColor(235, 240, 245);
        for (int i = 0; i <= 14; ++i) drawRect(150 + i * 500.0f / 14 - 1.5f, 340, 3, 52);
        setColor(255, 255, 255, 90); drawQuad(180, 342, 230, 342, 260, 390, 210, 390);
        // lower windows
        for (int i = 0; i < 3; ++i) {
            setColor(110, 170, 210); drawRect(165 + i * 60, 262, 50, 62); drawRect(465 + i * 60, 262, 50, 62);
            setColor(235, 240, 245); drawRect(188 + i * 60, 262, 3, 62); drawRect(488 + i * 60, 262, 3, 62);
        }
        // entrance
        setColor(55, 90, 130);   drawRect(360, 230, 80, 80);
        setColor(235, 240, 245); drawRect(398, 230, 4, 80);
        setColor(70, 80, 95);    drawRect(345, 310, 110, 10);
        setColor(25, 40, 90);    drawRect(345, 322, 110, 16);
        setColor(255, 210, 60);  drawTextCentered(400, 326, "CHECK-IN", GLUT_BITMAP_HELVETICA_12);
    }
}

void drawAirport() {
    // sky and clouds
    drawRectGrad(0, 110, WORLD_W, WORLD_H - 110, 200, 228, 250, 80, 150, 225);
    setColor(255, 245, 190, 110); drawCircle(560, 520, 46);
    setColor(255, 245, 200);      drawCircle(560, 520, 26);
    drawCloud(cloudA, 470, 1.3f); drawCloud(cloudB, 420, 1.0f); drawCloud(cloudA + 340, 510, 0.8f);
    drawPlane(skyPlaneX, 395, 0.45f, false);                // small plane high in the sky

    // concrete apron and runway
    drawRectGrad(0, 110, WORLD_W, 120, 150, 152, 156, 185, 187, 190);
    setColor(60, 62, 66);   drawRect(0, 0, WORLD_W, 110);
    setColor(240, 200, 40); drawRect(0, 106, WORLD_W, 4);
    setColor(235, 235, 235);
    for (int i = 0; i < 12; ++i) drawRect(i * 70.0f + 10, 52, 40, 4);

    drawTerminal();
    drawDepartureBoard();
    drawGlobe(715, 495, 46);

    drawPlane(planeX, 62, 1.0f, true);                       // plane taxiing along the runway

    // title
    setColor(255, 255, 255, 200); drawTextCentered(401, 563, "World Wonders - Choose Your Destination", GLUT_BITMAP_TIMES_ROMAN_24);
    setColor(15, 30, 85);         drawTextCentered(400, 565, "World Wonders - Choose Your Destination", GLUT_BITMAP_TIMES_ROMAN_24);

    // destination buttons
    for (int i = 0; i < 5; ++i) {
        float x, y, w, h; buttonRect(i, x, y, w, h);
        char label[32]; std::snprintf(label, sizeof(label), "%d  %s", i + 1, names[i]);
        drawButton(x, y, w, h, label, i == hoverButton, bcol[i][0], bcol[i][1], bcol[i][2]);
    }
}

void updateAirport(int value) {
    float dt = value / 1000.0f;
    t += dt;
    planeX += 60.0f * dt;     if (planeX > 950)  planeX = -150;
    skyPlaneX -= 25.0f * dt;  if (skyPlaneX < -100) skyPlaneX = 900;
    cloudA += 9.0f * dt;      if (cloudA > 1000) cloudA -= 1250;
    cloudB += 14.0f * dt;     if (cloudB > 1000) cloudB -= 1250;
}

int airportButtonAt(float px, float py) {
    for (int i = 0; i < 5; ++i) {
        float x, y, w, h; buttonRect(i, x, y, w, h);
        if (px >= x && px <= x + w && py >= y && py <= y + h) return i;
    }
    return -1;
}

void airportHover(float x, float y) { hoverButton = airportButtonAt(x, y); }
