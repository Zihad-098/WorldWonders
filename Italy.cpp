// Italy.cpp - The Colosseum: three tiers of arches in a curved facade, partly ruined, sun and clouds move.
#include <cmath>
#include "Italy.h"
#include "Common.h"

namespace {
    float t = 0, sunP = 0.15f;
    float cloudA = 150, cloudB = 560;

    const int   N = 26;
    const float TIER = 64.0f, BASE = 100.0f;

    void drawPine(float x, float y, float s) {
        setColor(95, 65, 40);  drawRect(x - 3 * s, y, 6 * s, 52 * s);
        setColor(45, 100, 50); drawEllipse(x, y + 62 * s, 30 * s, 12 * s);
        setColor(60, 120, 58); drawEllipse(x - 8 * s, y + 66 * s, 20 * s, 9 * s);
    }

    void drawBay(float x0, float x1, float th, int levels, bool attic) {
        float bw = x1 - x0;
        float sh = 0.72f + 0.28f * cosf(th);
        for (int l = 0; l < levels; ++l) {
            float y = BASE + l * TIER;
            setColor((int)(214 * sh), (int)(190 * sh), (int)(150 * sh));
            drawRect(x0, y, bw + 0.6f, TIER);
            setColor((int)(180 * sh), (int)(156 * sh), (int)(120 * sh));
            drawRect(x0, y + TIER - 5, bw + 0.6f, 5);
            setColor(78, 58, 44);
            drawArch(0.5f * (x0 + x1), y + 6, bw * 0.62f, 46);
            setColor(120, 96, 72);
            drawArch(0.5f * (x0 + x1), y + 6, bw * 0.62f * 0.55f, 30);
        }
        if (attic) {
            float y = BASE + levels * TIER;
            setColor((int)(205 * sh), (int)(180 * sh), (int)(140 * sh));
            drawRect(x0, y, bw + 0.6f, 32);
            setColor(78, 58, 44);
            drawRect(x0 + bw * 0.33f, y + 8, bw * 0.34f, 14);
        }
    }
}

void drawItaly() {
    drawRectGrad(0, 0, WORLD_W, WORLD_H, 215, 232, 245, 80, 150, 225);

    // sun travelling across the sky
    float sx = lerpf(90, 710, sunP);
    float sy = 420 + 120 * sinf(PI_F * sunP);
    setColor(255, 240, 170, 80); drawCircle(sx, sy, 62);
    setColor(255, 245, 190);     drawCircle(sx, sy, 32);
    drawCloud(cloudA, 500, 1.3f); drawCloud(cloudB, 450, 1.0f);

    // distant hills
    drawHillLayer(210, 25, 0.01f, 0.5f, 150, 175, 150);

    // inner ring visible where the outer wall has collapsed
    float x[N + 1], th[N + 1];
    for (int i = 0; i <= N; ++i) {
        th[i] = -1.45f + i * (2.9f / N);
        x[i]  = 400 + 290 * sinf(th[i]);
    }
    for (int i = 0; i < N; ++i) {
        float tm = 0.5f * (th[i] + th[i + 1]);
        if (tm < -0.1f) {
            setColor(128, 104, 80); drawRect(x[i], BASE, x[i + 1] - x[i] + 0.6f, 3 * TIER + 8);
            setColor(70, 52, 40);   drawArch(0.5f * (x[i] + x[i + 1]), BASE + TIER + 6, (x[i + 1] - x[i]) * 0.5f, 40);
        }
    }
    // outer wall bays (left side collapsed in steps, right side intact)
    for (int i = 0; i < N; ++i) {
        float tm = 0.5f * (th[i] + th[i + 1]);
        int levels; bool attic;
        if      (tm < -1.05f) { levels = 1; attic = false; }
        else if (tm < -0.7f)  { levels = 2; attic = false; }
        else if (tm < -0.1f)  { levels = 3; attic = false; }
        else                  { levels = 3; attic = true;  }
        drawBay(x[i], x[i + 1], tm, levels, attic);
    }
    setColor(110, 85, 62, 130);
    for (int i = 0; i <= N; i += 1) drawLine(x[i], BASE, x[i], BASE + 3 * TIER, 1);

    // plaza
    drawRectGrad(0, 0, WORLD_W, 100, 178, 163, 140, 205, 190, 165);
    setColor(120, 105, 85, 90);
    for (int i = -8; i <= 8; ++i) drawLine(400 + i * 10.0f, 100, 400 + i * 72.0f, 0, 1);
    for (int k = 0; k < 4; ++k) drawLine(0, 15 + k * 22.0f, WORLD_W, 15 + k * 22.0f, 1);

    // stone pines
    drawPine(55, 60, 1.4f); drawPine(745, 55, 1.5f); drawPine(130, 80, 1.0f); drawPine(680, 82, 1.0f);

    // waving Italian flag
    static const int green[3] = { 0, 146, 70 }, white[3] = { 245, 245, 245 }, red[3] = { 206, 43, 55 };
    setColor(70, 50, 30); drawRect(228, 12, 4, 104);
    drawWavingFlag(232, 114, 42, 26, t, green, white, red);
}

void updateItaly(int value) {
    float dt = value / 1000.0f;
    t += dt;
    sunP += dt / 70.0f;  if (sunP > 1.0f) sunP = 0.0f;
    cloudA += 12.0f * dt; if (cloudA > 920) cloudA = -120;
    cloudB += 8.0f * dt;  if (cloudB > 920) cloudB = -120;
}
