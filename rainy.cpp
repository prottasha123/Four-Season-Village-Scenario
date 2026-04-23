/*  ================================================================
    RAINY SEASON
    Animations :  falling rain drops        (2D Animation – GL_LINES)
                  drifting storm clouds     (2D Animation)
                  lightning bolt flash      (2D Animation – GL_LINE_LOOP)
                  puddle ripple rings       (2D Rotation via glRotatef)
    Primitives  :  GL_QUADS  GL_TRIANGLES  GL_POLYGON  GL_LINES
                   GL_LINE_LOOP   Circle-by-GL_POLYGON
    ================================================================ */

#include "rainy.h"
#include <GL/glut.h>
#include <math.h>
#include <stdlib.h>

#define PI 3.14159265f

/* ================================================================
   Animation state
   ================================================================ */

/* -- Rain drops ------------------------------------------------- */
#define RAIN_COUNT 120
static float r_dropX[RAIN_COUNT];
static float r_dropY[RAIN_COUNT];
static float r_dropLen[RAIN_COUNT];   /* each drop has slightly varied length */
static bool  r_rainInit = false;

/* -- Storm clouds ----------------------------------------------- */
static float r_cloud1X = 5.0f;
static float r_cloud2X = 38.0f;
static float r_cloud3X = 70.0f;

/* -- Lightning -------------------------------------------------- */
static int   r_lightTimer    = 120;   /* frames until next bolt */
static bool  r_lightActive   = false;
static int   r_lightFlash    = 0;     /* flash-on frame counter */
static float r_boltX         = 45.0f; /* strike x position */

/* -- Puddle ripple rotation ------------------------------------- */
static float r_rippleAngle1  = 0.0f;
static float r_rippleAngle2  = 0.0f;
static float r_rippleScale1  = 1.0f;  /* pulsing scale */
static float r_rippleScale2  = 1.0f;
static bool  r_rippleGrow1   = true;
static bool  r_rippleGrow2   = true;

/* ================================================================
   Helper — circle via GL_POLYGON
   ================================================================ */
static void circleR(float cx, float cy, float r)
{
    glBegin(GL_POLYGON);
    for(int i = 0; i < 100; i++)
    {
        float a = 2.0f * PI * i / 100.0f;
        glVertex2f(cx + r * cosf(a), cy + r * sinf(a));
    }
    glEnd();
}

/* Ellipse via GL_POLYGON */
static void ellipseR(float cx, float cy, float rx, float ry)
{
    glBegin(GL_POLYGON);
    for(int i = 0; i < 100; i++)
    {
        float a = 2.0f * PI * i / 100.0f;
        glVertex2f(cx + rx * cosf(a), cy + ry * sinf(a));
    }
    glEnd();
}

/* Ellipse outline via GL_LINE_LOOP */
static void ellipseLoopR(float cx, float cy, float rx, float ry)
{
    glBegin(GL_LINE_LOOP);
    for(int i = 0; i < 60; i++)
    {
        float a = 2.0f * PI * i / 60.0f;
        glVertex2f(cx + rx * cosf(a), cy + ry * sinf(a));
    }
    glEnd();
}

/* ================================================================
   Init rain drops (random spread across scene)
   ================================================================ */
static void initRain()
{
    for(int i = 0; i < RAIN_COUNT; i++)
    {
        r_dropX[i]   = -2.0f + (float)(rand() % 102);
        r_dropY[i]   = 14.0f + (float)(rand() % 55);
        r_dropLen[i] =  1.2f + (float)(rand() % 3) * 0.4f;
    }
    r_rainInit = true;
}

/* ================================================================
   Update animation state (called ~60fps by main timer)
   ================================================================ */
void updateRainyAnimation()
{
    if(!r_rainInit) initRain();

    /* --- rain drops fall diagonally (wind from right) --- */
    for(int i = 0; i < RAIN_COUNT; i++)
    {
        r_dropY[i] -= 0.55f;   /* fall speed */
        r_dropX[i] -= 0.18f;   /* wind drift */
        if(r_dropY[i] < 12.0f)
        {
            /* reset to random top position */
            r_dropY[i] = 55.0f + (float)(rand() % 15);
            r_dropX[i] = (float)(rand() % 104);
        }
    }

    /* --- storm clouds drift slowly right --- */
    r_cloud1X += 0.018f;  if(r_cloud1X > 115.0f) r_cloud1X = -28.0f;
    r_cloud2X += 0.012f;  if(r_cloud2X > 115.0f) r_cloud2X = -28.0f;
    r_cloud3X += 0.022f;  if(r_cloud3X > 115.0f) r_cloud3X = -28.0f;

    /* --- lightning countdown --- */
    if(!r_lightActive)
    {
        r_lightTimer--;
        if(r_lightTimer <= 0)
        {
            r_lightActive = true;
            r_lightFlash  = 8;   /* show bolt for 8 frames */
            r_boltX = 20.0f + (float)(rand() % 60);
            r_lightTimer  = 180 + rand() % 200;
        }
    }
    else
    {
        r_lightFlash--;
        if(r_lightFlash <= 0)
            r_lightActive = false;
    }

    /* --- puddle ripple: scale pulse + rotation --- */
    r_rippleAngle1 += 1.2f;
    if(r_rippleAngle1 >= 360.0f) r_rippleAngle1 -= 360.0f;

    r_rippleAngle2 += 0.8f;
    if(r_rippleAngle2 >= 360.0f) r_rippleAngle2 -= 360.0f;

    if(r_rippleGrow1) { r_rippleScale1 += 0.012f; if(r_rippleScale1 >= 1.35f) r_rippleGrow1 = false; }
    else              { r_rippleScale1 -= 0.012f; if(r_rippleScale1 <= 0.70f) r_rippleGrow1 = true;  }

    if(r_rippleGrow2) { r_rippleScale2 += 0.008f; if(r_rippleScale2 >= 1.30f) r_rippleGrow2 = false; }
    else              { r_rippleScale2 -= 0.008f; if(r_rippleScale2 <= 0.72f) r_rippleGrow2 = true;  }
}

/* ================================================================
   Sky — heavy overcast gradient (dark slate top → steel-blue horizon)
   ================================================================ */
static void drawRainySky()
{
    /* Lightning flare — full sky brightens briefly */
    if(r_lightActive && r_lightFlash > 5)
    {
        glBegin(GL_QUADS);
            glColor3ub(185, 195, 215);
            glVertex2f(-2,  40);
            glVertex2f(100, 40);
            glColor3ub(140, 155, 185);
            glVertex2f(100, 80);
            glVertex2f(-2,  80);
        glEnd();
        return;
    }

    glBegin(GL_QUADS);
        glColor3ub(80,  95, 115);   /* horizon: dark steel-blue   */
        glVertex2f(-2,  40);
        glVertex2f(100, 40);
        glColor3ub(35,  42,  58);   /* zenith:  near-black slate  */
        glVertex2f(100, 80);
        glVertex2f(-2,  80);
    glEnd();
}

/* ================================================================
   Storm Clouds — thick, dark, layered using GL_POLYGON circles
   ================================================================ */
static void drawStormCloud(float cx, float cy)
{
    /* Dark underbelly base */
    glColor3ub(52, 56, 65);
    ellipseR(cx + 5.0f, cy - 1.5f, 8.5f, 3.0f);

    /* Main dark cloud body */
    glColor3ub(68, 72, 82);
    circleR(cx,        cy,        4.8f);
    circleR(cx + 5.5f, cy + 2.0f, 6.0f);
    circleR(cx + 11.0f,cy,        4.8f);
    circleR(cx + 5.5f, cy - 1.5f, 3.8f);

//    /* Mid-tone wisps */
//    glColor3ub(88, 94, 108);
//    circleR(cx + 2.5f, cy + 2.5f, 3.2f);
//    circleR(cx + 8.5f, cy + 2.5f, 3.2f);
//
//    /* Bright highlight ridge */
//    glColor3ub(102, 110, 128);
//    circleR(cx + 5.5f, cy + 3.8f, 3.5f);
//    circleR(cx + 2.0f, cy + 2.0f, 2.0f);
//    circleR(cx + 9.0f, cy + 2.0f, 2.0f);
}

/* ================================================================
   Lightning bolt — zigzag via GL_LINE_LOOP, with glow pass
   ================================================================ */
static void drawLightning()
{
    if(!r_lightActive) return;

    float bx = r_boltX;
    float by = 62.0f;   /* top of bolt (from cloud base) */

    /* Outer glow (thick, semi-white) */
    glColor3ub(200, 215, 255);
    glLineWidth(4.5f);
    glBegin(GL_LINE_LOOP);
        glVertex2f(bx,           by);
        glVertex2f(bx - 2.2f,    by - 6.0f);
        glVertex2f(bx + 1.5f,    by - 6.0f);
        glVertex2f(bx - 1.8f,    by - 13.0f);
        glVertex2f(bx + 2.5f,    by - 13.0f);
        glVertex2f(bx - 0.5f,    by - 20.0f);
        glVertex2f(bx + 0.5f,    by - 20.0f);
        glVertex2f(bx - 1.8f,    by - 13.0f);
        glVertex2f(bx + 2.5f,    by - 13.0f);
        glVertex2f(bx + 1.5f,    by - 6.0f);
        glVertex2f(bx - 2.2f,    by - 6.0f);
    glEnd();

    /* Core bright bolt */
    glColor3ub(255, 255, 180);
    glLineWidth(2.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2f(bx,           by);
        glVertex2f(bx - 2.2f,    by - 6.0f);
        glVertex2f(bx + 1.5f,    by - 6.0f);
        glVertex2f(bx - 1.8f,    by - 13.0f);
        glVertex2f(bx + 2.5f,    by - 13.0f);
        glVertex2f(bx - 0.5f,    by - 20.0f);
        glVertex2f(bx + 0.5f,    by - 20.0f);
        glVertex2f(bx - 1.8f,    by - 13.0f);
        glVertex2f(bx + 2.5f,    by - 13.0f);
        glVertex2f(bx + 1.5f,    by - 6.0f);
        glVertex2f(bx - 2.2f,    by - 6.0f);
    glEnd();
    glLineWidth(1.0f);
}

/* ================================================================
   Rain drops — diagonal GL_LINES (wind-driven)
   ================================================================ */
static void drawRain()
{
    glLineWidth(1.0f);
    for(int i = 0; i < RAIN_COUNT; i++)
    {
        /* Vary alpha feel by varying brightness in rows */
        int bright = 155 + (i % 5) * 18;
        glColor3ub((unsigned char)bright,
                   (unsigned char)(bright + 12),
                   (unsigned char)(bright + 35));

        glBegin(GL_LINES);
            glVertex2f(r_dropX[i],                       r_dropY[i]);
            glVertex2f(r_dropX[i] + r_dropLen[i] * 0.45f,
                       r_dropY[i] - r_dropLen[i] * 1.6f);
        glEnd();
    }
}

/* ================================================================
   Hills — rain-soaked, very dark olive/forest greens
   ================================================================ */
static void drawRainyHills()
{
    /* Dark Grey Hill (Background) */
    glColor3ub(40, 38, 37); // Original (77, 74, 73) -> Much Darker
    glBegin(GL_TRIANGLES);
        glVertex2f(5,60); glVertex2f(-20,43); glVertex2f(25,43);
    glEnd();

    /* Deep Green Hill 1 */
    glColor3ub(20, 35, 13); // Original (38, 68, 26)
    glBegin(GL_TRIANGLES);
        glVertex2f(4,50); glVertex2f(-10,40); glVertex2f(25,40);
    glEnd();

    /* Deep Green Hill 2 */
    glColor3ub(22, 38, 15); // Original (44, 76, 30)
    glBegin(GL_TRIANGLES);
        glVertex2f(31,49); glVertex2f(10,40); glVertex2f(55,40);
    glEnd();

    /* Deep Green Hill 3 */
    glColor3ub(18, 32, 12); // Original (36, 64, 24)
    glBegin(GL_TRIANGLES);
        glVertex2f(53,64); glVertex2f(33,40); glVertex2f(85,40);
    glEnd();

    /* Deep Green Hill 4 */
    glColor3ub(21, 36, 14); // Original (42, 72, 28)
    glBegin(GL_TRIANGLES);
        glVertex2f(50,51); glVertex2f(36,40); glVertex2f(65,40);
    glEnd();

    /* Deep Green Hill 5 */
    glColor3ub(14, 25, 9);  // Original (28, 50, 18)
    glBegin(GL_TRIANGLES);
        glVertex2f(62,60); glVertex2f(50,40); glVertex2f(75,40);
    glEnd();

    /* Deep Green Hill 6 */
    glColor3ub(25, 41, 17); // Original (50, 82, 34)
    glBegin(GL_TRIANGLES);
        glVertex2f(80,60); glVertex2f(60,40); glVertex2f(95,40);
    glEnd();

    /* Deep Green Hill 7 */
    glColor3ub(27, 44, 19); // Original (55, 88, 38)
    glBegin(GL_TRIANGLES);
        glVertex2f(93,52); glVertex2f(73,40); glVertex2f(120,40);
    glEnd();
}

/* ================================================================
   Trees — dark rain-soaked greens, brown trunks
   ================================================================ */
static void drawRainyTrees()
{
    /* Trunk colour */
    const unsigned char tR = 72, tG = 48, tB = 26;

    /* ---- Circle Trees ---- */
    glColor3ub(14, 68, 14);  circleR(0,39,5);
    glColor3ub(tR,tG,tB);
    glBegin(GL_TRIANGLES); glVertex2f(0,39); glVertex2f(-1,32); glVertex2f(1,32); glEnd();

    glColor3ub(18, 75, 18);  circleR(10,37,4.5f);
    glColor3ub(tR,tG,tB);
    glBegin(GL_TRIANGLES); glVertex2f(10,37); glVertex2f(9,30); glVertex2f(11,30); glEnd();

    glColor3ub(14, 68, 14);  circleR(15,13,4.5f);
    glColor3ub(tR,tG,tB);
    glBegin(GL_TRIANGLES); glVertex2f(15,13); glVertex2f(14,8); glVertex2f(16,8); glEnd();

    glColor3ub(10, 58, 10);  circleR(90,39,8);
    glColor3ub(tR,tG,tB);
    glBegin(GL_TRIANGLES); glVertex2f(90,42); glVertex2f(91,35); glVertex2f(89,35); glEnd();

    glColor3ub(20, 72, 16);  circleR(90,31,6);
    glColor3ub(tR,tG,tB);
    glBegin(GL_TRIANGLES); glVertex2f(90,33); glVertex2f(91,22); glVertex2f(89,22); glEnd();

    glColor3ub(14, 68, 14);  circleR(23,10,4.5f);
    glColor3ub(tR,tG,tB);
    glBegin(GL_TRIANGLES); glVertex2f(23,10); glVertex2f(22,5); glVertex2f(21,5); glEnd();

    glColor3ub(18, 75, 18);  circleR(30,37,4.5f);
    glColor3ub(tR,tG,tB);
    glBegin(GL_TRIANGLES); glVertex2f(30,37); glVertex2f(29,30); glVertex2f(31,30); glEnd();

    /* ---- Triangle Trees (4 layers, all dark wet greens) ---- */
    /* L1=darkest(18,72,12)  L2=(28,88,18)  L3=(38,105,24)  L4=(48,118,30) */

    /* TT-01 */
    glColor3ub(tR,tG,tB);
    glBegin(GL_QUADS);
    glVertex2f(4.8f,9);glVertex2f(6.8f,9);glVertex2f(6.8f,15);glVertex2f(4.8f,15);glEnd();
    glColor3ub(18,72,12);  glBegin(GL_TRIANGLES);glVertex2f(5,25);glVertex2f(-4,15);glVertex2f(14,15);glEnd();
    glColor3ub(28,88,18);  glBegin(GL_TRIANGLES);glVertex2f(5,30);glVertex2f(-2,20);glVertex2f(12,20);glEnd();
    glColor3ub(38,105,24); glBegin(GL_TRIANGLES);glVertex2f(5,35);glVertex2f(0,25);glVertex2f(10,25);glEnd();
    glColor3ub(48,118,30); glBegin(GL_TRIANGLES);glVertex2f(5,40);glVertex2f(1.5f,30);glVertex2f(8.5f,30);glEnd();

    /* TT-02 */
    glColor3ub(tR,tG,tB);
    glBegin(GL_QUADS);
    glVertex2f(14.6f,23);glVertex2f(15.4f,23);glVertex2f(15.4f,25);glVertex2f(14.6f,25);glEnd();
    glColor3ub(18,72,12);  glBegin(GL_TRIANGLES);glVertex2f(15,31);glVertex2f(10,25);glVertex2f(20,25);glEnd();
    glColor3ub(28,88,18);  glBegin(GL_TRIANGLES);glVertex2f(15,34);glVertex2f(11,28);glVertex2f(19,28);glEnd();
    glColor3ub(38,105,24); glBegin(GL_TRIANGLES);glVertex2f(15,37);glVertex2f(12,31);glVertex2f(18,31);glEnd();
    glColor3ub(48,118,30); glBegin(GL_TRIANGLES);glVertex2f(15,40);glVertex2f(13,34);glVertex2f(17,34);glEnd();

    /* TT-03 */
    glColor3ub(tR,tG,tB);
    glBegin(GL_QUADS);
    glVertex2f(22,19);glVertex2f(23.5f,19);glVertex2f(23.5f,24);glVertex2f(22,24);glEnd();
    glColor3ub(18,72,12);  glBegin(GL_TRIANGLES);glVertex2f(22.75f,30);glVertex2f(17,22);glVertex2f(28.5f,22);glEnd();
    glColor3ub(28,88,18);  glBegin(GL_TRIANGLES);glVertex2f(22.75f,33);glVertex2f(18,25);glVertex2f(27.5f,25);glEnd();
    glColor3ub(38,105,24); glBegin(GL_TRIANGLES);glVertex2f(22.75f,36);glVertex2f(19,28);glVertex2f(26.5f,28);glEnd();
    glColor3ub(48,118,30); glBegin(GL_TRIANGLES);glVertex2f(22.75f,39);glVertex2f(20,31);glVertex2f(25.5f,31);glEnd();

    /* TT-04 */
    glColor3ub(tR,tG,tB);
    glBegin(GL_QUADS);
    glVertex2f(42,29);glVertex2f(43.5f,29);glVertex2f(43.5f,34);glVertex2f(42,34);glEnd();
    glColor3ub(18,72,12);  glBegin(GL_TRIANGLES);glVertex2f(42.75f,40);glVertex2f(37,32);glVertex2f(48.5f,32);glEnd();
    glColor3ub(28,88,18);  glBegin(GL_TRIANGLES);glVertex2f(42.75f,43);glVertex2f(38,35);glVertex2f(47.5f,35);glEnd();
    glColor3ub(38,105,24); glBegin(GL_TRIANGLES);glVertex2f(42.75f,46);glVertex2f(39,38);glVertex2f(46.5f,38);glEnd();
    glColor3ub(48,118,30); glBegin(GL_TRIANGLES);glVertex2f(42.75f,49);glVertex2f(40,41);glVertex2f(45.5f,41);glEnd();

    /* TT-05 */
    glColor3ub(tR,tG,tB);
    glBegin(GL_QUADS);
    glVertex2f(79.25f,21);glVertex2f(80.75f,21);glVertex2f(80.75f,26);glVertex2f(79.25f,26);glEnd();
    glColor3ub(18,72,12);  glBegin(GL_TRIANGLES);glVertex2f(80,32);glVertex2f(74.25f,24);glVertex2f(85.75f,24);glEnd();
    glColor3ub(28,88,18);  glBegin(GL_TRIANGLES);glVertex2f(80,35);glVertex2f(75.25f,27);glVertex2f(84.75f,27);glEnd();
    glColor3ub(38,105,24); glBegin(GL_TRIANGLES);glVertex2f(80,38);glVertex2f(76.25f,30);glVertex2f(83.75f,30);glEnd();
    glColor3ub(48,118,30); glBegin(GL_TRIANGLES);glVertex2f(80,41);glVertex2f(77.25f,33);glVertex2f(82.75f,33);glEnd();

    /* TT-06 */
    glColor3ub(tR,tG,tB);
    glBegin(GL_QUADS);
    glVertex2f(49.25f,25);glVertex2f(50.75f,25);glVertex2f(50.75f,30);glVertex2f(49.25f,30);glEnd();
    glColor3ub(18,72,12);  glBegin(GL_TRIANGLES);glVertex2f(50,36);glVertex2f(44.25f,28);glVertex2f(55.75f,28);glEnd();
    glColor3ub(28,88,18);  glBegin(GL_TRIANGLES);glVertex2f(50,39);glVertex2f(45.25f,31);glVertex2f(54.75f,31);glEnd();
    glColor3ub(38,105,24); glBegin(GL_TRIANGLES);glVertex2f(50,42);glVertex2f(46.25f,34);glVertex2f(53.75f,34);glEnd();
    glColor3ub(48,118,30); glBegin(GL_TRIANGLES);glVertex2f(50,45);glVertex2f(47.25f,37);glVertex2f(52.75f,37);glEnd();

    /* TT-07 */
    glColor3ub(tR,tG,tB);
    glBegin(GL_QUADS);
    glVertex2f(94.8f,-5);glVertex2f(96.8f,-5);glVertex2f(96.8f,1);glVertex2f(94.8f,1);glEnd();
    glColor3ub(18,72,12);  glBegin(GL_TRIANGLES);glVertex2f(95,11);glVertex2f(86,1);glVertex2f(104,1);glEnd();
    glColor3ub(28,88,18);  glBegin(GL_TRIANGLES);glVertex2f(95,16);glVertex2f(88,6);glVertex2f(102,6);glEnd();
    glColor3ub(38,105,24); glBegin(GL_TRIANGLES);glVertex2f(95,21);glVertex2f(90,11);glVertex2f(100,11);glEnd();
    glColor3ub(48,118,30); glBegin(GL_TRIANGLES);glVertex2f(95,26);glVertex2f(91.5f,16);glVertex2f(98.5f,16);glEnd();
}

/* ================================================================
   Bushes — waterlogged dark greens
   ================================================================ */
static void drawRainyBushes()
{
    glColor3ub(48, 105, 28);  circleR(10, 2, 8);
    glColor3ub(30,  72, 16);  circleR(0,  1, 5);
    glColor3ub(62, 120, 36);  circleR(19, 0, 4);

    glColor3ub(48, 105, 28);  circleR(70, 2, 8);
    glColor3ub(30,  72, 16);  circleR(60, 1, 5);
    glColor3ub(62, 120, 36);  circleR(79, 0, 4);
    glColor3ub(30,  72, 16);  circleR(87, 0, 6);
    glColor3ub(62, 120, 36);  circleR(98, 0, 7);
}

/* ================================================================
   Ground — wet dark earth, with mist strip at horizon
   ================================================================ */
static void drawRainyGround()
{
    /* Ground-01 (upper) */
    glColor3ub(66, 102, 6);
    glBegin(GL_QUADS);
    glVertex2f(-2,28);glVertex2f(100,28);
    glVertex2f(100,40);glVertex2f(-2,40);
    glEnd();

    /* Ground-02 */
    glColor3ub(62, 115, 38);
    glBegin(GL_POLYGON);
    glVertex2f(-2,15);glVertex2f(24,15);
    glVertex2f(100,15);glVertex2f(100,30);
    glVertex2f(20,28);glVertex2f(-2,28);
    glEnd();

    /* Ground-03 (front) */
    glColor3ub(46, 88, 28);
    glBegin(GL_QUADS);
    glVertex2f(-2,12);glVertex2f(100,12);
    glVertex2f(100,-2);glVertex2f(-2,-2);
    glEnd();

    /* Wet-mud dark strip at road edge */
    glColor3ub(32, 58, 18);
    glBegin(GL_QUADS);
    glVertex2f(-2,12);glVertex2f(100,12);
    glVertex2f(100,13);glVertex2f(-2,13);
    glEnd();

    /* Misty ground-fog near hills (translucency faked with light overlay) */
    glColor3ub(75, 88, 98);
    glBegin(GL_QUADS);
    glVertex2f(-2,38);glVertex2f(100,38);
    glVertex2f(100,40);glVertex2f(-2,40);
    glEnd();
}

/* ================================================================
   Puddles — animated ripple rings using 2D Rotation (glRotatef)
   Each puddle: filled ellipse base + two rotating GL_LINE_LOOP rings
   ================================================================ */
static void drawPuddles()
{
    /* --- Puddle 1 (on ground, left side) --- */
    glColor3ub(38, 58, 80);        /* dark water base */
    ellipseR(18.0f, 8.5f, 5.5f, 1.6f);

    /* Highlight shimmer strip */
    glColor3ub(72, 102, 138);
    ellipseR(17.0f, 9.0f, 2.2f, 0.5f);

    /* Ripple ring 1 — rotating oval (2D Rotation) */
    glPushMatrix();
        glTranslatef(18.0f, 8.5f, 0.0f);
        glRotatef(r_rippleAngle1, 0.0f, 0.0f, 1.0f);   /* 2D rotation */
        glScalef(r_rippleScale1, 1.0f, 1.0f);
        glColor3ub(88, 128, 175);
        glLineWidth(1.2f);
        ellipseLoopR(0.0f, 0.0f, 5.5f, 1.6f);
    glPopMatrix();

    /* Ripple ring 2 — counter-rotating, offset */
    glPushMatrix();
        glTranslatef(18.0f, 8.5f, 0.0f);
        glRotatef(-r_rippleAngle1 * 0.6f, 0.0f, 0.0f, 1.0f);
        glScalef(r_rippleScale1 * 1.15f, 1.0f, 1.0f);
        glColor3ub(62, 95, 140);
        glLineWidth(0.8f);
        ellipseLoopR(0.0f, 0.0f, 5.5f, 1.6f);
    glPopMatrix();

    /* --- Puddle 2 (right side) --- */
    glColor3ub(38, 58, 80);
    ellipseR(75.0f, 7.0f, 7.0f, 2.0f);

    glColor3ub(72, 102, 138);
    ellipseR(74.0f, 7.5f, 2.8f, 0.6f);

    glPushMatrix();
        glTranslatef(75.0f, 7.0f, 0.0f);
        glRotatef(r_rippleAngle2, 0.0f, 0.0f, 1.0f);   /* 2D rotation */
        glScalef(r_rippleScale2, 1.0f, 1.0f);
        glColor3ub(88, 128, 175);
        glLineWidth(1.2f);
        ellipseLoopR(0.0f, 0.0f, 7.0f, 2.0f);
    glPopMatrix();

    glPushMatrix();
        glTranslatef(75.0f, 7.0f, 0.0f);
        glRotatef(-r_rippleAngle2 * 0.5f, 0.0f, 0.0f, 1.0f);
        glScalef(r_rippleScale2 * 1.2f, 1.0f, 1.0f);
        glColor3ub(62, 95, 140);
        glLineWidth(0.8f);
        ellipseLoopR(0.0f, 0.0f, 7.0f, 2.0f);
    glPopMatrix();

    glLineWidth(1.0f);
}

/* ================================================================
   Road — wet dark asphalt with water-reflection sheen
   ================================================================ */
static void drawRainyRoad()
{
    /* Wet asphalt — nearly black with blue tint */
    glColor3ub(38, 42, 52);
    glBegin(GL_QUADS);
    glVertex2f(-2,12);glVertex2f(100,12);
    glVertex2f(100,15);glVertex2f(-2,15);
    glEnd();

    /* Water reflection sheen strip */
    glColor3ub(55, 68, 88);
    glBegin(GL_QUADS);
    glVertex2f(-2, 12.8f);glVertex2f(100, 12.8f);
    glVertex2f(100, 13.5f);glVertex2f(-2, 13.5f);
    glEnd();

    /* Barely visible white edge lines */
    glColor3ub(110, 115, 125);
    glLineWidth(1.0f);
    glBegin(GL_LINES);
    glVertex2f(-2, 12.2f); glVertex2f(100, 12.2f);
    glVertex2f(-2, 14.8f); glVertex2f(100, 14.8f);
    glEnd();
}

/* ================================================================
   Houses — wet, muted, cold-shifted palette
   ================================================================ */
static void drawRainyHouses()
{
    /* ===== House-01 ===== */
    glColor3ub(168, 155, 135);    /* wet grey-beige walls */
    glBegin(GL_POLYGON);
    glVertex2f(31,26);glVertex2f(31,31);glVertex2f(35,34);
    glVertex2f(39,31);glVertex2f(39,26);
    glEnd();

    glColor3ub(135, 122, 105);
    glBegin(GL_QUADS);
    glVertex2f(31,26);glVertex2f(29,28);glVertex2f(29,31);glVertex2f(31,31);
    glEnd();

    /* Windows — dim grey-blue (overcast reflection) */
    glColor3ub(88, 105, 128);
    glBegin(GL_QUADS);
    glVertex2f(32,27.5f);glVertex2f(34,27.5f);glVertex2f(34,29.5f);glVertex2f(32,29.5f);
    glVertex2f(36,27.5f);glVertex2f(38,27.5f);glVertex2f(38,29.5f);glVertex2f(36,29.5f);
    glEnd();

    /* Window frames — GL_LINE_LOOP */
    glColor3ub(62, 55, 45);
    glBegin(GL_LINE_LOOP);
    glVertex2f(32,27.5f);glVertex2f(34,27.5f);glVertex2f(34,29.5f);glVertex2f(32,29.5f);
    glEnd();
    glBegin(GL_LINE_LOOP);
    glVertex2f(36,27.5f);glVertex2f(38,27.5f);glVertex2f(38,29.5f);glVertex2f(36,29.5f);
    glEnd();

    /* Window bars — GL_LINES */
    glBegin(GL_LINES);
    glVertex2f(33,27.5f);glVertex2f(33,29.5f);
    glVertex2f(32,28.5f);glVertex2f(34,28.5f);
    glVertex2f(37,27.5f);glVertex2f(37,29.5f);
    glVertex2f(36,28.5f);glVertex2f(38,28.5f);
    glEnd();

    /* Dark wet terracotta roof */
    glColor3ub(110, 48, 35);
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
    glColor3ub(185, 148, 138);     /* muted dusty-rose front */
    glBegin(GL_POLYGON);
    glVertex2f(54,26);glVertex2f(62,26);glVertex2f(62,33);
    glVertex2f(58,37);glVertex2f(54,33);
    glEnd();


    glLineWidth(5.0f);
    glColor3ub(72, 48, 24);
    glBegin(GL_LINES);
    glVertex2f(58, 37);glVertex2f(54, 33);
    glEnd();
    glLineWidth(1.0f);

    glColor3ub(125, 148, 128);     /* grey-green extension wing */
    glBegin(GL_QUADS);
    glVertex2f(62,26);glVertex2f(73,26);glVertex2f(73,33);glVertex2f(62,33);
    glEnd();

    /* Extension windows */
    glColor3ub(78, 98, 122);
    glBegin(GL_QUADS);
    glVertex2f(64,28);glVertex2f(66.5f,28);glVertex2f(66.5f,31);glVertex2f(64,31);
    glVertex2f(68.5f,28);glVertex2f(71,28);glVertex2f(71,31);glVertex2f(68.5f,31);
    glEnd();

    glColor3ub(62,55,45);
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

    glColor3ub(95, 28, 45);
    glBegin(GL_QUADS);
    glVertex2f(62,33);glVertex2f(74,33);glVertex2f(71,37);glVertex2f(58,37);
    glEnd();

    glColor3ub(145, 95, 162);
    glBegin(GL_POLYGON);
    glVertex2f(65,36);glVertex2f(67,35);glVertex2f(69,36);
    glVertex2f(69,42);glVertex2f(65,42);
    glEnd();

    glColor3ub(162, 148, 52);
    glBegin(GL_TRIANGLES);
    glVertex2f(64,42);glVertex2f(70,42);glVertex2f(67,46);
    glEnd();

    glColor3ub(72, 48, 24);
    glBegin(GL_QUADS);
    glVertex2f(57,26.1f);glVertex2f(59,26.1f);glVertex2f(59,31);glVertex2f(57,31);
    glEnd();

    /* ===== House-03 ===== */
    glColor3ub(148, 130, 108);
    glBegin(GL_QUADS);
    glVertex2f(50,20);glVertex2f(50,26);glVertex2f(60,26);glVertex2f(60,20);
    glEnd();

    glColor3ub(128, 58, 42);
    glBegin(GL_QUADS);
    glVertex2f(49,26);glVertex2f(60,26);glVertex2f(65,30);glVertex2f(52,30);
    glEnd();

    glColor3ub(172, 155, 108);
    glBegin(GL_POLYGON);
    glVertex2f(60,26);glVertex2f(65,30);glVertex2f(70,26);
    glVertex2f(70,21);glVertex2f(60,20);
    glEnd();


    glLineWidth(5.0f);
    glColor3ub(128, 58, 42);
    glBegin(GL_LINES);
    glVertex2f(64.9,29.9);glVertex2f(69.9,25.9);
    glEnd();


    glColor3ub(72, 48, 24);
    glBegin(GL_QUADS);
    glVertex2f(53, 20); glVertex2f(56, 20);
    glVertex2f(56, 25); glVertex2f(53, 25);
    glEnd();

    glColor3ub(78, 98, 122);
    glBegin(GL_QUADS);
    glVertex2f(63,22);glVertex2f(67,22);glVertex2f(67,26);glVertex2f(63,26);
    glEnd();

    glLineWidth(1.0f);
    glColor3ub(62,55,45);
    glBegin(GL_LINE_LOOP);
    glVertex2f(63,22);glVertex2f(67,22);glVertex2f(67,26);glVertex2f(63,26);
    glEnd();

    glBegin(GL_LINES);
    glVertex2f(65,22);glVertex2f(65,26);
    glVertex2f(63,24);glVertex2f(67,24);
    glEnd();
}

/* ================================================================
   Master call — full rainy scene draw order
   ================================================================ */
void drawRainyScene()
{
    if(!r_rainInit) initRain();

    drawRainySky();
    drawStormCloud(r_cloud1X,  63.5f);
    drawStormCloud(r_cloud2X,  60.5f);
    drawStormCloud(r_cloud3X,  62.0f);
    drawLightning();
    drawRainyHills();
    drawRainyGround();
    drawRainyRoad();
    drawRainyTrees();
    drawRainyHouses();
    drawRainyBushes();
    //drawPuddles();
    drawRain();           /* rain drawn last so it appears over everything */
}
