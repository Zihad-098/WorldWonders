// Common.cpp - shared drawing helpers.
#include "Common.h"

bool backHover = false;

static const float BACK_X = 12, BACK_Y = 556, BACK_W = 150, BACK_H = 32;

float lerpf(float a, float b, float t) { return a + (b - a) * t; }
float clampf(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }

void setColor(int r, int g, int b, int a) { glColor4ub((GLubyte)r, (GLubyte)g, (GLubyte)b, (GLubyte)a); }

void drawRect(float x, float y, float w, float h) {
    glBegin(GL_QUADS);
    glVertex2f(x, y); glVertex2f(x + w, y); glVertex2f(x + w, y + h); glVertex2f(x, y + h);
    glEnd();
}

void drawRectGrad(float x, float y, float w, float h, int r1, int g1, int b1, int r2, int g2, int b2) {
    glBegin(GL_QUADS);
    glColor3ub((GLubyte)r1, (GLubyte)g1, (GLubyte)b1);
    glVertex2f(x, y); glVertex2f(x + w, y);
    glColor3ub((GLubyte)r2, (GLubyte)g2, (GLubyte)b2);
    glVertex2f(x + w, y + h); glVertex2f(x, y + h);
    glEnd();
}

void drawTri(float x1, float y1, float x2, float y2, float x3, float y3) {
    glBegin(GL_TRIANGLES);
    glVertex2f(x1, y1); glVertex2f(x2, y2); glVertex2f(x3, y3);
    glEnd();
}

void drawQuad(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4) {
    glBegin(GL_QUADS);
    glVertex2f(x1, y1); glVertex2f(x2, y2); glVertex2f(x3, y3); glVertex2f(x4, y4);
    glEnd();
}

void drawEllipse(float cx, float cy, float rx, float ry, int seg) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= seg; ++i) {
        float a = 2.0f * PI_F * i / seg;
        glVertex2f(cx + rx * cosf(a), cy + ry * sinf(a));
    }
    glEnd();
}

void drawCircle(float cx, float cy, float r, int seg) { drawEllipse(cx, cy, r, r, seg); }

void drawHalfEllipse(float cx, float cy, float rx, float ry, int seg) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= seg; ++i) {
        float a = PI_F * i / seg;
        glVertex2f(cx + rx * cosf(a), cy + ry * sinf(a));
    }
    glEnd();
}

void drawEllipseOutline(float cx, float cy, float rx, float ry, float width, int seg) {
    glLineWidth(width);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < seg; ++i) {
        float a = 2.0f * PI_F * i / seg;
        glVertex2f(cx + rx * cosf(a), cy + ry * sinf(a));
    }
    glEnd();
    glLineWidth(1.0f);
}

void drawLine(float x1, float y1, float x2, float y2, float width) {
    glLineWidth(width);
    glBegin(GL_LINES);
    glVertex2f(x1, y1); glVertex2f(x2, y2);
    glEnd();
    glLineWidth(1.0f);
}

void drawArch(float cx, float yBase, float w, float h) {
    float r = w * 0.5f;
    float straight = h - r;
    if (straight < 0) straight = 0;
    drawRect(cx - r, yBase, w, straight);
    drawHalfEllipse(cx, yBase + straight, r, r);
}

void drawProfileY(const float (*pts)[2], int n, float yBase) {
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i < n; ++i) {
        glVertex2f(pts[i][0], pts[i][1]);
        glVertex2f(pts[i][0], yBase);
    }
    glEnd();
}

void drawProfileX(const float (*pts)[2], int n, float xBase) {
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i < n; ++i) {
        glVertex2f(pts[i][0], pts[i][1]);
        glVertex2f(xBase, pts[i][1]);
    }
    glEnd();
}

void drawHillLayer(float base, float amp, float freq, float phase, int r, int g, int b) {
    setColor(r, g, b);
    glBegin(GL_QUAD_STRIP);
    for (float x = 0; x <= WORLD_W + 10; x += 10) {
        float y = base + amp * sinf(x * freq + phase) + amp * 0.4f * sinf(x * freq * 2.3f + phase * 1.7f);
        glVertex2f(x, y);
        glVertex2f(x, 0);
    }
    glEnd();
}

void drawCloud(float x, float y, float s, int alpha) {
    setColor(255, 255, 255, alpha);
    drawEllipse(x, y, 34 * s, 14 * s);
    drawCircle(x - 18 * s, y + 8 * s, 15 * s);
    drawCircle(x + 6 * s, y + 13 * s, 19 * s);
    drawCircle(x + 26 * s, y + 5 * s, 13 * s);
}

void drawRoundTree(float x, float y, float s) {
    setColor(100, 70, 40);
    drawRect(x - 3 * s, y, 6 * s, 18 * s);
    setColor(50, 115, 50);
    drawCircle(x, y + 30 * s, 16 * s);
    setColor(60, 130, 55);
    drawCircle(x - 9 * s, y + 24 * s, 11 * s);
    drawCircle(x + 9 * s, y + 24 * s, 11 * s);
}

void drawWavingFlag(float x, float yTop, float w, float h, float t,
                    const int* c0, const int* c1, const int* c2) {
    const int seg = 12;
    for (int i = 0; i < seg; ++i) {
        float f0 = (float)i / seg, f1 = (float)(i + 1) / seg;
        float w0 = sinf(t * 5.0f + f0 * 5.0f) * 3.0f * f0;
        float w1 = sinf(t * 5.0f + f1 * 5.0f) * 3.0f * f1;
        const int* c = (i < seg / 3) ? c0 : (i < 2 * seg / 3 ? c1 : c2);
        setColor(c[0], c[1], c[2]);
        drawQuad(x + w * f0, yTop + w0, x + w * f1, yTop + w1,
                 x + w * f1, yTop - h + w1, x + w * f0, yTop - h + w0);
    }
}

// ---- text ----------------------------------------------------------------
void drawText(float x, float y, const char* s, void* font) {
    glRasterPos2f(x, y);
    for (const char* c = s; *c; ++c) glutBitmapCharacter(font, *c);
}

float textWidth(const char* s, void* font) {
    return (float)glutBitmapLength(font, (const unsigned char*)s);
}

void drawTextCentered(float cx, float y, const char* s, void* font) {
    drawText(cx - textWidth(s, font) * 0.5f, y, s, font);
}

// ---- UI ------------------------------------------------------------------
void drawButton(float x, float y, float w, float h, const char* label, bool hover, int r, int g, int b) {
    int lift = hover ? 45 : 0;
    setColor(0, 0, 0, 90);
    drawRect(x + 3, y - 3, w, h);
    drawRectGrad(x, y, w, h,
                 (int)clampf((float)(r + lift - 25), 0, 255), (int)clampf((float)(g + lift - 25), 0, 255), (int)clampf((float)(b + lift - 25), 0, 255),
                 (int)clampf((float)(r + lift + 25), 0, 255), (int)clampf((float)(g + lift + 25), 0, 255), (int)clampf((float)(b + lift + 25), 0, 255));
    setColor(255, 255, 255, hover ? 255 : 200);
    glLineWidth(hover ? 3.0f : 2.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x, y); glVertex2f(x + w, y); glVertex2f(x + w, y + h); glVertex2f(x, y + h);
    glEnd();
    glLineWidth(1.0f);
    setColor(255, 255, 255);
    drawTextCentered(x + w * 0.5f, y + h * 0.5f - 6, label, GLUT_BITMAP_HELVETICA_18);
}

void drawBackButton() {
    drawButton(BACK_X, BACK_Y, BACK_W, BACK_H, "< Back to Airport", backHover, 40, 60, 100);
}

bool backButtonHit(float x, float y) {
    return x >= BACK_X && x <= BACK_X + BACK_W && y >= BACK_Y && y <= BACK_Y + BACK_H;
}

void drawHelpLine(bool airport) {
    setColor(0, 0, 0, 150);
    drawRect(0, 0, WORLD_W, 20);
    setColor(255, 255, 255);
    const char* s = airport
        ? "Click a destination or press 1-5  |  Space: pause  |  Esc: exit"
        : "1-5: destination  |  A: airport  |  Space: pause  |  +/-: zoom  |  Arrows: pan (when zoomed)  |  Esc: exit";
    drawTextCentered(WORLD_W * 0.5f, 6, s, GLUT_BITMAP_HELVETICA_12);
}

void drawPausedBadge() {
    setColor(0, 0, 0, 160);
    drawRect(WORLD_W - 110, WORLD_H - 36, 100, 26);
    setColor(255, 220, 80);
    drawTextCentered(WORLD_W - 60, WORLD_H - 29, "PAUSED", GLUT_BITMAP_HELVETICA_18);
}
