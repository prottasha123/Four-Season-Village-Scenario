/*  ================================================================
    SUMMER SEASON
    Animations :  rotating sun rays  (2D Rotation via glRotatef)
                  drifting clouds    (2D Animation)
                  flying bird flock  (2D Animation + GL_LINE_LOOP)
    Primitives  :  GL_QUADS  GL_TRIANGLES  GL_POLYGON  GL_LINES
                   GL_LINE_LOOP   Circle-by-GL_POLYGON
    ================================================================ */

#include "summer.h"
#include <GL/glut.h>
#include <math.h>

#define PI 3.14159265f

/* ================================================================
   Animation state variables
   ================================================================ */
static float s_sunAngle = 0.0f;
static float s_cloud1X  = 10.0f;
static float s_cloud2X  = 50.0f;
static float s_birdX    = -8.0f;
static float s_sunX  = -10.0f;

float sunX = s_sunX;
float sunY = 60.0f;


static float s_wingAngle    = 0.0f;
static int   s_wingDirection = 1;

void updateSummerAnimation()
{
    s_sunAngle += 0.35f;
    if(s_sunAngle >= 360.0f) s_sunAngle -= 360.0f;

    s_cloud1X += 0.040f;
    if(s_cloud1X > 112.0f) s_cloud1X = -20.0f;

    s_cloud2X += 0.025f;
    if(s_cloud2X > 112.0f) s_cloud2X = -20.0f;

    s_birdX += 0.055f;
    if(s_birdX > 108.0f) s_birdX = -22.0f;

    if(s_wingDirection == 1) {
        s_wingAngle += 1.8f;
        if(s_wingAngle > 25.0f) s_wingDirection = -1;
    } else {
        s_wingAngle -= 1.8f;
        if(s_wingAngle < -25.0f) s_wingDirection = 1;
    }


//    s_sunAngle += 0.35f;
//    if(s_sunAngle >= 360.0f) s_sunAngle -= 360.0f;

    // Sun movement
    s_sunX += 0.04f;
    if(s_sunX > 112.0f) s_sunX = -20.0f;




}

/* ================================================================
   Helper — circle via GL_POLYGON
   ================================================================ */
static void circle(float cx, float cy, float r)
{
    glBegin(GL_POLYGON);
    for(int i = 0; i < 100; i++)
    {
        float a = 2.0f * PI * i / 100.0f;
        glVertex2f(cx + r * cosf(a), cy + r * sinf(a));
    }
    glEnd();
}

/* ================================================================
   Sky — realistic summer blue gradient (per-vertex colour)
   ================================================================ */
static void drawSky()
{
    glBegin(GL_QUADS);
        glColor3ub(178, 222, 255);
        glVertex2f(-2,  40);
        glVertex2f(100, 40);
        glColor3ub(22,  92, 188);
        glVertex2f(100, 80);
        glVertex2f(-2,  80);
    glEnd();
}

/* ================================================================
   Clouds — 2D Animation
   ================================================================ */
static void drawCloud(float cx, float cy)
{
    glColor3ub(248, 251, 255);
    circle(cx,        cy,        3.2f);
    circle(cx + 4.5f, cy + 1.5f, 4.2f);
    circle(cx + 9.0f, cy,        3.2f);
    circle(cx + 4.5f, cy - 1.2f, 2.8f);
}

/* ================================================================
   Sun — SCORCHING HOT look
   Smaller disc, deep orange-red heat corona,
   blazing white-orange rays, intense heat shimmer rings
   ================================================================ */
static void drawSun()
{
    float sunX = s_sunX;
    float sunY = 60.0f;

    /* 1. Outermost heat shimmer */
    glColor3ub(220, 60, 0);
    circle(sunX, sunY, 5.8f);

    /* 2. Mid corona */
    glColor3ub(255, 110, 0);
    circle(sunX, sunY, 4.6f);

    /* 3. Inner corona */
    glColor3ub(255, 175, 0);
    circle(sunX, sunY, 3.5f);

    /* 4. Rotating rays */
    glPushMatrix();
        glTranslatef(sunX, sunY, 0.0f);
        glRotatef(s_sunAngle, 0.0f, 0.0f, 1.0f);

        for(int i = 0; i < 12; i++)
        {
            float angle  = i * 30.0f * PI / 180.0f;
            float rayLen = (i % 2 == 0) ? 8.5f : 6.0f;

            glBegin(GL_POLYGON);
                glColor3ub(255, 140, 0);
                glVertex2f(0.6f * cosf(angle + 0.12f),
                           0.6f * sinf(angle + 0.12f));

                glVertex2f(0.6f * cosf(angle - 0.12f),
                           0.6f * sinf(angle - 0.12f));

                glColor3ub(255, 255, 220);
                glVertex2f(rayLen * cosf(angle),
                           rayLen * sinf(angle));
            glEnd();
        }
    glPopMatrix();

    /* 5. Main disc */
    glColor3ub(255, 245, 80);
    circle(sunX, sunY, 2.8f);

    /* 6. Core */
    glColor3ub(255, 255, 240);
    circle(sunX, sunY, 1.4f);

    /* 7. Highlight */
    glColor3ub(255, 255, 255);
    circle(sunX - 0.6f, sunY + 0.6f, 0.7f);
}

/* ================================================================
   Birds — Hierarchical Rotation Animation
   ================================================================ */
static void drawSingleBird(float x, float y)
{
    glPushMatrix();
        glTranslatef(x, y, 0.0f);
        glColor3ub(10, 10, 10);
        glLineWidth(2.2f);

        glBegin(GL_POINTS);
            glVertex2f(0.0f, 0.0f);
        glEnd();

        /* Left wing */
        glPushMatrix();
            glRotatef(s_wingAngle, 0.0f, 0.0f, 1.0f);
            glBegin(GL_LINES);
                glVertex2f(0.0f,  0.0f);
                glVertex2f(-2.2f, 0.8f);
            glEnd();
        glPopMatrix();

        /* Right wing */
        glPushMatrix();
            glRotatef(-s_wingAngle, 0.0f, 0.0f, 1.0f);
            glBegin(GL_LINES);
                glVertex2f(0.0f, 0.0f);
                glVertex2f(2.2f, 0.8f);
            glEnd();
        glPopMatrix();
    glPopMatrix();
}

static void drawBirds(float bx, float by)
{
    drawSingleBird(bx,        by);
    drawSingleBird(bx + 4.5f, by + 1.2f);
    drawSingleBird(bx + 9.0f, by - 0.7f);
    glLineWidth(1.0f);
}

/* ================================================================
   Hills — scorched dry summer: golden-brown, burnt olive,
           parched earth tones (not fresh green)
   ================================================================ */
static void drawHills()
{
    /* Hill-01 — dark burnt olive (far back, in shade) */
    glColor3ub(88, 82, 28);
    glBegin(GL_TRIANGLES);
    glVertex2f(5,60); glVertex2f(-20,43); glVertex2f(25,43); glEnd();

    /* Hill-02 — dry golden-olive */
    glColor3ub(112, 102, 35);
    glBegin(GL_TRIANGLES);
    glVertex2f(4,50); glVertex2f(-10,40); glVertex2f(25,40); glEnd();

    /* Hill-03 — dusty khaki-brown */
    glColor3ub(128, 115, 42);
    glBegin(GL_TRIANGLES);
    glVertex2f(31,49); glVertex2f(10,40); glVertex2f(55,40); glEnd();

    /* Hill-04 — scorched earth brown */
    glColor3ub(95, 82, 28);
    glBegin(GL_TRIANGLES);
    glVertex2f(53,64); glVertex2f(33,40); glVertex2f(85,40); glEnd();

    /* Hill-05 — dry yellow-green */
    glColor3ub(118, 108, 38);
    glBegin(GL_TRIANGLES);
    glVertex2f(50,51); glVertex2f(36,40); glVertex2f(65,40); glEnd();

    /* Hill-06 — deep parched shadow */
    glColor3ub(78, 70, 22);
    glBegin(GL_TRIANGLES);
    glVertex2f(62,60); glVertex2f(50,40); glVertex2f(75,40); glEnd();

    /* Hill-07 — warm straw-gold */
    glColor3ub(138, 122, 46);
    glBegin(GL_TRIANGLES);
    glVertex2f(80,60); glVertex2f(60,40); glVertex2f(95,40); glEnd();

    /* Hill-08 — bright dry grass */
    glColor3ub(155, 138, 52);
    glBegin(GL_TRIANGLES);
    glVertex2f(93,52); glVertex2f(73,40); glVertex2f(120,40); glEnd();
}

/* ================================================================
   Trees — same design, same greens (trees stay lush)
   ================================================================ */
static void drawTrees()
{
    /* -------- Circle Trees -------- */
    glColor3ub(24,105,24); circle(0,39,5);
    glColor3ub(101,67,33);
    glBegin(GL_TRIANGLES);
    glVertex2f(0,39); glVertex2f(-1,32); glVertex2f(1,32); glEnd();

    glColor3ub(34,115,28); circle(10,37,4.5f);
    glColor3ub(101,67,33);
    glBegin(GL_TRIANGLES);
    glVertex2f(10,37); glVertex2f(9,30); glVertex2f(11,30); glEnd();

    glColor3ub(24,105,24); circle(15,13,4.5f);
    glColor3ub(101,67,33);
    glBegin(GL_TRIANGLES);
    glVertex2f(15,13); glVertex2f(14,8); glVertex2f(16,8); glEnd();

    glColor3ub(17,94,17); circle(90,39,8);
    glColor3ub(101,67,33);
    glBegin(GL_TRIANGLES);
    glVertex2f(90,42); glVertex2f(91,35); glVertex2f(89,35); glEnd();

    glColor3ub(44,125,27); circle(90,31,6);
    glColor3ub(101,67,33);
    glBegin(GL_TRIANGLES);
    glVertex2f(90,33); glVertex2f(91,22); glVertex2f(89,22); glEnd();

    glColor3ub(24,105,24); circle(23,10,4.5f);
    glColor3ub(101,67,33);
    glBegin(GL_TRIANGLES);
    glVertex2f(23,10); glVertex2f(22,5); glVertex2f(21,5); glEnd();

    glColor3ub(34,115,28); circle(30,37,4.5f);
    glColor3ub(101,67,33);
    glBegin(GL_TRIANGLES);
    glVertex2f(30,37); glVertex2f(29,30); glVertex2f(31,30); glEnd();

    /* -------- Triangle Trees -------- */
    /* TT-01 */
    glColor3ub(101,67,33);
    glBegin(GL_QUADS);
    glVertex2f(4.8f,9);glVertex2f(6.8f,9);glVertex2f(6.8f,15);glVertex2f(4.8f,15);glEnd();
    glColor3ub(27,112,17);
    glBegin(GL_TRIANGLES);glVertex2f(5,25);glVertex2f(-4,15);glVertex2f(14,15);glEnd();
    glColor3ub(40,140,27);
    glBegin(GL_TRIANGLES);glVertex2f(5,30);glVertex2f(-2,20);glVertex2f(12,20);glEnd();
    glColor3ub(54,160,38);
    glBegin(GL_TRIANGLES);glVertex2f(5,35);glVertex2f(0,25);glVertex2f(10,25);glEnd();
    glColor3ub(70,182,50);
    glBegin(GL_TRIANGLES);glVertex2f(5,40);glVertex2f(1.5f,30);glVertex2f(8.5f,30);glEnd();

    /* TT-02 */
    glColor3ub(101,67,33);
    glBegin(GL_QUADS);
    glVertex2f(14.6f,23);glVertex2f(15.4f,23);glVertex2f(15.4f,25);glVertex2f(14.6f,25);glEnd();
    glColor3ub(27,112,17);
    glBegin(GL_TRIANGLES);glVertex2f(15,31);glVertex2f(10,25);glVertex2f(20,25);glEnd();
    glColor3ub(40,140,27);
    glBegin(GL_TRIANGLES);glVertex2f(15,34);glVertex2f(11,28);glVertex2f(19,28);glEnd();
    glColor3ub(54,160,38);
    glBegin(GL_TRIANGLES);glVertex2f(15,37);glVertex2f(12,31);glVertex2f(18,31);glEnd();
    glColor3ub(70,182,50);
    glBegin(GL_TRIANGLES);glVertex2f(15,40);glVertex2f(13,34);glVertex2f(17,34);glEnd();

    /* TT-03 */
    glColor3ub(101,67,33);
    glBegin(GL_QUADS);
    glVertex2f(22,19);glVertex2f(23.5f,19);glVertex2f(23.5f,24);glVertex2f(22,24);glEnd();
    glColor3ub(27,112,17);
    glBegin(GL_TRIANGLES);glVertex2f(22.75f,30);glVertex2f(17,22);glVertex2f(28.5f,22);glEnd();
    glColor3ub(40,140,27);
    glBegin(GL_TRIANGLES);glVertex2f(22.75f,33);glVertex2f(18,25);glVertex2f(27.5f,25);glEnd();
    glColor3ub(54,160,38);
    glBegin(GL_TRIANGLES);glVertex2f(22.75f,36);glVertex2f(19,28);glVertex2f(26.5f,28);glEnd();
    glColor3ub(70,182,50);
    glBegin(GL_TRIANGLES);glVertex2f(22.75f,39);glVertex2f(20,31);glVertex2f(25.5f,31);glEnd();

    /* TT-04 */
    glColor3ub(101,67,33);
    glBegin(GL_QUADS);
    glVertex2f(42,29);glVertex2f(43.5f,29);glVertex2f(43.5f,34);glVertex2f(42,34);glEnd();
    glColor3ub(27,112,17);
    glBegin(GL_TRIANGLES);glVertex2f(42.75f,40);glVertex2f(37,32);glVertex2f(48.5f,32);glEnd();
    glColor3ub(40,140,27);
    glBegin(GL_TRIANGLES);glVertex2f(42.75f,43);glVertex2f(38,35);glVertex2f(47.5f,35);glEnd();
    glColor3ub(54,160,38);
    glBegin(GL_TRIANGLES);glVertex2f(42.75f,46);glVertex2f(39,38);glVertex2f(46.5f,38);glEnd();
    glColor3ub(70,182,50);
    glBegin(GL_TRIANGLES);glVertex2f(42.75f,49);glVertex2f(40,41);glVertex2f(45.5f,41);glEnd();

    /* TT-05 */
    glColor3ub(101,67,33);
    glBegin(GL_QUADS);
    glVertex2f(79.25f,21);glVertex2f(80.75f,21);glVertex2f(80.75f,26);glVertex2f(79.25f,26);glEnd();
    glColor3ub(27,112,17);
    glBegin(GL_TRIANGLES);glVertex2f(80,32);glVertex2f(74.25f,24);glVertex2f(85.75f,24);glEnd();
    glColor3ub(40,140,27);
    glBegin(GL_TRIANGLES);glVertex2f(80,35);glVertex2f(75.25f,27);glVertex2f(84.75f,27);glEnd();
    glColor3ub(54,160,38);
    glBegin(GL_TRIANGLES);glVertex2f(80,38);glVertex2f(76.25f,30);glVertex2f(83.75f,30);glEnd();
    glColor3ub(70,182,50);
    glBegin(GL_TRIANGLES);glVertex2f(80,41);glVertex2f(77.25f,33);glVertex2f(82.75f,33);glEnd();

    /* TT-06 */
    glColor3ub(101,67,33);
    glBegin(GL_QUADS);
    glVertex2f(49.25f,25);glVertex2f(50.75f,25);glVertex2f(50.75f,30);glVertex2f(49.25f,30);glEnd();
    glColor3ub(27,112,17);
    glBegin(GL_TRIANGLES);glVertex2f(50,36);glVertex2f(44.25f,28);glVertex2f(55.75f,28);glEnd();
    glColor3ub(40,140,27);
    glBegin(GL_TRIANGLES);glVertex2f(50,39);glVertex2f(45.25f,31);glVertex2f(54.75f,31);glEnd();
    glColor3ub(54,160,38);
    glBegin(GL_TRIANGLES);glVertex2f(50,42);glVertex2f(46.25f,34);glVertex2f(53.75f,34);glEnd();
    glColor3ub(70,182,50);
    glBegin(GL_TRIANGLES);glVertex2f(50,45);glVertex2f(47.25f,37);glVertex2f(52.75f,37);glEnd();

    /* TT-07 */
    glColor3ub(101,67,33);
    glBegin(GL_QUADS);
    glVertex2f(94.8f,-5);glVertex2f(96.8f,-5);glVertex2f(96.8f,1);glVertex2f(94.8f,1);glEnd();
    glColor3ub(27,112,17);
    glBegin(GL_TRIANGLES);glVertex2f(95,11);glVertex2f(86,1);glVertex2f(104,1);glEnd();
    glColor3ub(40,140,27);
    glBegin(GL_TRIANGLES);glVertex2f(95,16);glVertex2f(88,6);glVertex2f(102,6);glEnd();
    glColor3ub(54,160,38);
    glBegin(GL_TRIANGLES);glVertex2f(95,21);glVertex2f(90,11);glVertex2f(100,11);glEnd();
    glColor3ub(70,182,50);
    glBegin(GL_TRIANGLES);glVertex2f(95,26);glVertex2f(91.5f,16);glVertex2f(98.5f,16);glEnd();
}

/* ================================================================
   Bushes — summer greens (unchanged)
   ================================================================ */
static void drawBushes()
{
    glColor3ub(96, 175, 46);  circle(10, 2, 8);
    glColor3ub(56, 122, 22);  circle(0,  1, 5);
    glColor3ub(126,198, 56);  circle(19, 0, 4);

    glColor3ub(96, 175, 46);  circle(70, 2, 8);
    glColor3ub(56, 122, 22);  circle(60, 1, 5);
    glColor3ub(126,198, 56);  circle(79, 0, 4);
    glColor3ub(56, 122, 22);  circle(87, 0, 6);
    glColor3ub(126,198, 56);  circle(98, 0, 7);
}

/* ================================================================
   Houses — realistic natural village palette
   House-01 : clean whitewash walls, burnt-orange clay roof
   House-02 : sandy mud-brick front, warm stone wing, deep red roof
   House-03 : light clay walls, rustic brown roof, ochre side
   ================================================================ */
static void drawHouses()
{
    /* ===== House-01 ===== */

    /* Whitewash walls — bright in the summer sun */
    glColor3ub(245, 240, 225);
    glBegin(GL_POLYGON);
    glVertex2f(31,26);glVertex2f(31,31);glVertex2f(35,34);
    glVertex2f(39,31);glVertex2f(39,26);
    glEnd();

    /* Shadowed side wall — slightly darker warm white */
    glColor3ub(210, 200, 182);
    glBegin(GL_QUADS);
    glVertex2f(31,26);glVertex2f(29,28);glVertex2f(29,31);glVertex2f(31,31);
    glEnd();

    /* Window glass — sky-blue reflection */
    glColor3ub(148, 205, 230);
    glBegin(GL_QUADS);
    glVertex2f(32,27.5f);glVertex2f(34,27.5f);glVertex2f(34,29.5f);glVertex2f(32,29.5f);
    glVertex2f(36,27.5f);glVertex2f(38,27.5f);glVertex2f(38,29.5f);glVertex2f(36,29.5f);
    glEnd();

    /* Window frames — GL_LINE_LOOP */
    glColor3ub(80, 58, 32);
    glLineWidth(1.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(32,27.5f);glVertex2f(34,27.5f);glVertex2f(34,29.5f);glVertex2f(32,29.5f);
    glEnd();
    glBegin(GL_LINE_LOOP);
    glVertex2f(36,27.5f);glVertex2f(38,27.5f);glVertex2f(38,29.5f);glVertex2f(36,29.5f);
    glEnd();

    /* Window cross bars — GL_LINES */
    glBegin(GL_LINES);
    glVertex2f(33,27.5f);glVertex2f(33,29.5f);
    glVertex2f(32,28.5f);glVertex2f(34,28.5f);
    glVertex2f(37,27.5f);glVertex2f(37,29.5f);
    glVertex2f(36,28.5f);glVertex2f(38,28.5f);
    glEnd();

    /* Burnt-orange clay roof */
    glColor3ub(188, 72, 38);
    glBegin(GL_QUADS);
    glVertex2f(28,31);glVertex2f(31,34);glVertex2f(35,34);glVertex2f(31,31);
    glEnd();
    glLineWidth(3.0f);
    glBegin(GL_LINES);
    glVertex2f(35,34);glVertex2f(39,31);
    glVertex2f(31,34);glVertex2f(35,34);
    glEnd();
    glLineWidth(1.0f);

    /* ===== House-02 ===== */

    /* Sandy mud-brick gabled front */
    glColor3ub(218, 172, 112);
    glBegin(GL_POLYGON);
    glVertex2f(54,26);glVertex2f(62,26);glVertex2f(62,33);
    glVertex2f(58,37);glVertex2f(54,33);
    glEnd();

    glLineWidth(5.0f);
    glColor3ub(145, 42, 28);
    glBegin(GL_LINES);
    glVertex2f(58, 37);glVertex2f(54, 33);
    glEnd();
    glLineWidth(1.0f);

    /* Warm stone extension wing */
    glColor3ub(195, 158, 102);
    glBegin(GL_QUADS);
    glVertex2f(62,26);glVertex2f(73,26);glVertex2f(73,33);glVertex2f(62,33);
    glEnd();

    /* Extension windows */
    glColor3ub(148, 205, 230);
    glBegin(GL_QUADS);
    glVertex2f(64,28);glVertex2f(66.5f,28);glVertex2f(66.5f,31);glVertex2f(64,31);
    glVertex2f(68.5f,28);glVertex2f(71,28);glVertex2f(71,31);glVertex2f(68.5f,31);
    glEnd();

    glColor3ub(80,58,32);
    glBegin(GL_LINE_LOOP);
    glVertex2f(64,28);glVertex2f(66.5f,28);glVertex2f(66.5f,31);glVertex2f(64,31);
    glEnd();
    glBegin(GL_LINE_LOOP);
    glVertex2f(68.5f,28);glVertex2f(71,28);glVertex2f(71,31);glVertex2f(68.5f,31);
    glEnd();

    glBegin(GL_LINES);
    glVertex2f(65.25f,28);glVertex2f(65.25f,31);
    glVertex2f(64,29.5f); glVertex2f(66.5f,29.5f);
    glVertex2f(69.75f,28);glVertex2f(69.75f,31);
    glVertex2f(68.5f,29.5f);glVertex2f(71,29.5f);
    glEnd();

    /* Deep rust-red connecting roof */
    glColor3ub(145, 42, 28);
    glBegin(GL_QUADS);
    glVertex2f(62,33);glVertex2f(74,33);glVertex2f(71,37);glVertex2f(58,37);
    glEnd();

    /* Warm ochre tower */
    glColor3ub(195, 148, 72);
    glBegin(GL_POLYGON);
    glVertex2f(65,36);glVertex2f(67,35);glVertex2f(69,36);
    glVertex2f(69,42);glVertex2f(65,42);
    glEnd();

    /* Burnt clay tower tip */
    glColor3ub(188, 72, 38);
    glBegin(GL_TRIANGLES);
    glVertex2f(64,42);glVertex2f(70,42);glVertex2f(67,46);
    glEnd();

    /* Dark wooden door */
    glColor3ub(88, 52, 18);
    glBegin(GL_QUADS);
    glVertex2f(57,26.1f);glVertex2f(59,26.1f);glVertex2f(59,31);glVertex2f(57,31);
    glEnd();

    /* ===== House-03 ===== */

    /* Light clay walls — sun-baked */
    glColor3ub(222, 195, 145);
    glBegin(GL_QUADS);
    glVertex2f(50,20);glVertex2f(50,26);glVertex2f(60,26);glVertex2f(60,20);
    glEnd();

    /* Rustic brown sloped roof */
    glColor3ub(158, 68, 38);
    glBegin(GL_QUADS);
    glVertex2f(49,26);glVertex2f(60,26);glVertex2f(65,30);glVertex2f(52,30);
    glEnd();

    /* Warm golden-ochre side section */
    glColor3ub(205, 165, 82);
    glBegin(GL_POLYGON);
    glVertex2f(60,26);glVertex2f(65,30);glVertex2f(70,26);
    glVertex2f(70,21);glVertex2f(60,20);
    glEnd();


    glLineWidth(5.0f);
    glColor3ub(158, 68, 38);
    glBegin(GL_LINES);
    glVertex2f(64.9,29.9);glVertex2f(69.9,25.9);
    glEnd();

    /* Dark wooden door*/
    glColor3ub(88, 52, 18);
    glBegin(GL_QUADS);
    glVertex2f(53, 20); glVertex2f(56, 20);
    glVertex2f(56, 25); glVertex2f(53, 25);
    glEnd();

    /* Window glass */
    glColor3ub(148, 205, 230);
    glBegin(GL_QUADS);
    glVertex2f(63,22);glVertex2f(67,22);glVertex2f(67,26);glVertex2f(63,26);
    glEnd();

    /* Window frame — GL_LINE_LOOP */
    glLineWidth(1.0f);
    glColor3ub(80,58,32);
    glBegin(GL_LINE_LOOP);
    glVertex2f(63,22);glVertex2f(67,22);glVertex2f(67,26);glVertex2f(63,26);
    glEnd();

    /* Window cross bars — GL_LINES */
    glBegin(GL_LINES);
    glVertex2f(65,22);glVertex2f(65,26);
    glVertex2f(63,24);glVertex2f(67,24);
    glEnd();
}

/* ================================================================
   Ground — dry summer heat: parched yellow-brown earth,
            scorched grass, baked soil
   ================================================================ */
static void drawGround()
{
    /* Ground-01 (upper strip — dry scorched grass) */
    glColor3ub(141, 166, 33);
    glBegin(GL_QUADS);
    glVertex2f(-2,28);glVertex2f(100,28);
    glVertex2f(100,40);glVertex2f(-2,40);
    glEnd();


    /* Ground-02 (mid layer — parched golden-brown) */
    glColor3ub(162, 145, 55);
    glBegin(GL_POLYGON);
    glVertex2f(-2,15);glVertex2f(24,15);
    glVertex2f(100,15);glVertex2f(100,30);
    glVertex2f(20,28);glVertex2f(-2,28);
    glEnd();

    /* Ground-03 (front strip — baked dry earth) */
    glColor3ub(132, 112, 42);
    glBegin(GL_QUADS);
    glVertex2f(-2,12);glVertex2f(100,12);
    glVertex2f(100,-2);glVertex2f(-2,-2);
    glEnd();
}

/* ================================================================
   Road — hot baked asphalt with edge lines and centre dashes
   ================================================================ */
static void drawRoad()
{
    /* Sun-bleached asphalt */
    glColor3ub(72, 70, 62);
    glBegin(GL_QUADS);
    glVertex2f(-2,12);glVertex2f(100,12);
    glVertex2f(100,15);glVertex2f(-2,15);
    glEnd();

    /* White edge lines — GL_LINES */
    glColor3ub(205, 205, 195);
    glLineWidth(1.0f);
    glBegin(GL_LINES);
    glVertex2f(-2, 12.25f); glVertex2f(100, 12.25f);
    glVertex2f(-2, 14.75f); glVertex2f(100, 14.75f);
    glEnd();

    /* Faded yellow centre dashes — bleached by sun */
    glColor3ub(225, 195, 0);
    for(float x = 0.0f; x < 98.0f; x += 8.0f)
    {
        glBegin(GL_QUADS);
        glVertex2f(x,      13.3f);
        glVertex2f(x+4.0f, 13.3f);
        glVertex2f(x+4.0f, 13.7f);
        glVertex2f(x,      13.7f);
        glEnd();
    }
}

/* ================================================================
   Master call — draw complete summer scene
   ================================================================ */
void drawSummerScene()
{
    drawSky();
    drawCloud(s_cloud1X, 63.0f);
    drawCloud(s_cloud2X, 60.2f);
    drawSun();
    drawBirds(s_birdX, 56.5f);
    drawHills();
    drawGround();
    drawRoad();
    drawTrees();
    drawHouses();
    drawBushes();
}
