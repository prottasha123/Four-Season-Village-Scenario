/*  ================================================================
    SPRING SEASON
    Animations :  falling cherry blossom petals  (2D Animation – GL_POLYGON)
                  flapping butterflies            (2D Animation + 2D Rotation)
                  swaying flowers                 (2D Rotation via glRotatef)
                  drifting light clouds           (2D Animation)
    Primitives  :  GL_QUADS  GL_TRIANGLES  GL_POLYGON  GL_LINES
                   GL_LINE_LOOP   Circle-by-GL_POLYGON
    ================================================================ */

#include "spring.h"
#include <GL/glut.h>
#include <math.h>
#include <stdlib.h>

#define PI 3.14159265f

/* ================================================================
   Animation state
   ================================================================ */
#define PETAL_COUNT 80
static float sp_petalX[PETAL_COUNT];
static float sp_petalY[PETAL_COUNT];
static float sp_petalAngle[PETAL_COUNT];
static float sp_petalRot[PETAL_COUNT];
static float sp_petalSpd[PETAL_COUNT];
static float sp_petalSwayPhase[PETAL_COUNT];
static bool  sp_petalInit = false;

#define BUTTERFLY_COUNT 4
static float sp_bfX[BUTTERFLY_COUNT];
static float sp_bfY[BUTTERFLY_COUNT];
static float sp_bfDX[BUTTERFLY_COUNT];
static float sp_bfDY[BUTTERFLY_COUNT];
static float sp_bfWingAngle[BUTTERFLY_COUNT];
static float sp_bfWingDir[BUTTERFLY_COUNT];

#define FLOWER_COUNT 8
static float sp_flowerSway[FLOWER_COUNT];
static float sp_flowerSwayDir[FLOWER_COUNT];

static float sp_cloud1X = 8.0f;
static float sp_cloud2X = 52.0f;

/* ================================================================
   Helper — circle via GL_POLYGON
   ================================================================ */
static void circleS(float cx, float cy, float r)
{
    glBegin(GL_POLYGON);
    for(int i = 0; i < 64; i++)
    {
        float a = 2.0f * PI * i / 64.0f;
        glVertex2f(cx + r * cosf(a), cy + r * sinf(a));
    }
    glEnd();
}

static void ellipseS(float cx, float cy, float rx, float ry)
{
    glBegin(GL_POLYGON);
    for(int i = 0; i < 64; i++)
    {
        float a = 2.0f * PI * i / 64.0f;
        glVertex2f(cx + rx * cosf(a), cy + ry * sinf(a));
    }
    glEnd();
}

/* ================================================================
   Init
   ================================================================ */
static void initSpring()
{
    for(int i = 0; i < PETAL_COUNT; i++)
    {
        sp_petalX[i]         = -2.0f + (float)(rand() % 102);
        sp_petalY[i]         = 14.0f + (float)(rand() % 55);
        sp_petalAngle[i]     = (float)(rand() % 360);
        sp_petalRot[i]       = 0.5f  + (float)(rand() % 4) * 0.4f;
        sp_petalSpd[i]       = 0.06f + (float)(rand() % 4) * 0.03f;
        sp_petalSwayPhase[i] = (float)(rand() % 628) * 0.01f;
    }

    float bfStartX[4] = {10.0f, 35.0f, 60.0f, 82.0f};
    float bfStartY[4] = {38.0f, 44.0f, 36.0f, 42.0f};
    for(int i = 0; i < BUTTERFLY_COUNT; i++)
    {
        sp_bfX[i]         = bfStartX[i];
        sp_bfY[i]         = bfStartY[i];
        sp_bfDX[i]        = 0.035f + i * 0.012f;
        sp_bfDY[i]        = 0.0f;
        sp_bfWingAngle[i] = 0.0f;
        sp_bfWingDir[i]   = 1.0f;
    }

    for(int i = 0; i < FLOWER_COUNT; i++)
    {
        sp_flowerSway[i]    = 0.0f;
        sp_flowerSwayDir[i] = (i % 2 == 0) ? 1.0f : -1.0f;
    }

    sp_petalInit = true;
}

/* ================================================================
   Update
   ================================================================ */
void updateSpringAnimation()
{
    if(!sp_petalInit) initSpring();

    for(int i = 0; i < PETAL_COUNT; i++)
    {
        sp_petalY[i]         -= sp_petalSpd[i];
        sp_petalX[i]         += sinf(sp_petalSwayPhase[i]) * 0.055f;
        sp_petalSwayPhase[i] += 0.022f;
        sp_petalAngle[i]     += sp_petalRot[i];
        if(sp_petalAngle[i] >= 360.0f) sp_petalAngle[i] -= 360.0f;
        if(sp_petalY[i] < 12.0f)
        {
            sp_petalY[i] = 62.0f + (float)(rand() % 6);
            sp_petalX[i] = -2.0f + (float)(rand() % 102);
        }
    }

    for(int i = 0; i < BUTTERFLY_COUNT; i++)
    {
        sp_bfX[i] += sp_bfDX[i];
        sp_bfY[i] += sinf(sp_bfX[i] * 0.15f) * 0.035f;
        if(sp_bfX[i] > 102.0f) sp_bfX[i] = -4.0f;

        sp_bfWingAngle[i] += sp_bfWingDir[i] * 4.5f;
        if(sp_bfWingAngle[i] >  38.0f) sp_bfWingDir[i] = -1.0f;
        if(sp_bfWingAngle[i] < -38.0f) sp_bfWingDir[i] =  1.0f;
    }

    for(int i = 0; i < FLOWER_COUNT; i++)
    {
        sp_flowerSway[i] += sp_flowerSwayDir[i] * 0.04f;
        if(sp_flowerSway[i] >  6.0f) sp_flowerSwayDir[i] = -1.0f;
        if(sp_flowerSway[i] < -6.0f) sp_flowerSwayDir[i] =  1.0f;
    }

    sp_cloud1X += 0.030f; if(sp_cloud1X > 115.0f) sp_cloud1X = -22.0f;
    sp_cloud2X += 0.018f; if(sp_cloud2X > 115.0f) sp_cloud2X = -22.0f;
}

/* ================================================================
   Sky
   ================================================================ */
static void drawSpringSky()
{
    glBegin(GL_QUADS);
        glColor3ub(190, 230, 255);
        glVertex2f(-2,  40);
        glVertex2f(100, 40);
        glColor3ub(72, 148, 225);
        glVertex2f(100, 80);
        glVertex2f(-2,  80);
    glEnd();

    glBegin(GL_QUADS);
        glColor3ub(255, 210, 175);
        glVertex2f(-2,  40);
        glVertex2f(100, 40);
        glColor3ub(190, 230, 255);
        glVertex2f(100, 46);
        glVertex2f(-2,  46);
    glEnd();
}

/* ================================================================
   Rainbow — 7 perfectly equal-width bands, no gaps
   Each band uses the same fixed width (bandW).
   rOuter[b] = outerStart - b * bandW
   rInner[b] = rOuter[b]  - bandW
   This guarantees every colour stripe is exactly the same size.
   ================================================================ */
static void drawRainbow()
{
    struct { unsigned char r, g, b; } cols[7] = {
        {255,  45,  20},   /* Red    */
        {255, 158,  20},   /* Orange */
        {255, 228,  20},   /* Yellow */
        { 50, 195,  50},   /* Green  */
        { 30, 128, 255},   /* Blue   */
        { 80,  48, 210},   /* Indigo */
        {170,  48, 195}    /* Violet */
    };

    float cx      = 50.0f;
    float cy      = 40.0f;
    float bandW   = 1.6f;          /* every band is exactly 1.6 units wide  */
    float rStart  = 28.0f;         /* outermost edge of the first (red) band */

    for(int b = 0; b < 7; b++)
    {
        float rOuter = rStart - b * bandW;   /* outer radius of band b */
        float rInner = rOuter - bandW;       /* inner radius — same gap always */

        glColor3ub(cols[b].r, cols[b].g, cols[b].b);

        glBegin(GL_POLYGON);

        /* Outer arc — left to right across the top (PI → 2PI) */
        for(int k = 0; k <= 60; k++)
        {
            float a = PI + PI * k / 60.0f;
            glVertex2f(cx + rOuter * cosf(a), cy - rOuter * sinf(a));
        }

        /* Inner arc — right to left (close the polygon) */
        for(int k = 60; k >= 0; k--)
        {
            float a = PI + PI * k / 60.0f;
            glVertex2f(cx + rInner * cosf(a), cy - rInner * sinf(a));
        }

        glEnd();
    }
}

/* ================================================================
   Sun
   ================================================================ */
static void drawSpringSun()
{
    glColor3ub(255, 248, 195);
    circleS(20.0f, 60.0f, 7.0f);

    glColor3ub(255, 238, 140);
    circleS(20.0f, 60.0f, 5.0f);

    glColor3ub(255, 222, 55);
    circleS(20.0f, 60.0f, 3.8f);

    glColor3ub(255, 252, 195);
    circleS(19.2f, 61.0f, 1.2f);

    glColor3ub(255, 230, 100);
    glLineWidth(1.8f);
    glBegin(GL_LINES);
    for(int i = 0; i < 8; i++)
    {
        float a = i * 45.0f * PI / 180.0f;
        glVertex2f(20.0f + 4.5f * cosf(a), 60.0f + 4.5f * sinf(a));
        glVertex2f(20.0f + 7.8f * cosf(a), 60.0f + 7.8f * sinf(a));
    }
    glEnd();
    glLineWidth(1.0f);
}

/* ================================================================
   Clouds
   ================================================================ */
static void drawSpringCloud(float cx, float cy)
{
    glColor3ub(255, 230, 230);
    ellipseS(cx + 5.0f, cy - 1.2f, 7.5f, 2.2f);

    glColor3ub(255, 255, 255);
    circleS(cx,         cy,        3.8f);
    circleS(cx + 5.0f,  cy + 2.0f, 5.2f);
    circleS(cx + 10.5f, cy,        3.8f);
    circleS(cx + 5.0f,  cy - 1.2f, 3.0f);

    glColor3ub(248, 252, 255);
    circleS(cx + 3.0f, cy + 2.8f, 2.5f);
    circleS(cx + 7.5f, cy + 3.0f, 2.8f);
    circleS(cx + 5.5f, cy + 4.2f, 2.0f);
}

/* ================================================================
   Hills
   ================================================================ */
static void drawSpringHills()
{
    glColor3ub(55, 118, 38);
    glBegin(GL_TRIANGLES);
    glVertex2f(5,60); glVertex2f(-20,43); glVertex2f(25,43); glEnd();

    glColor3ub(68, 138, 46);
    glBegin(GL_TRIANGLES);
    glVertex2f(4,50); glVertex2f(-10,40); glVertex2f(25,40); glEnd();

    glColor3ub(85, 155, 52);
    glBegin(GL_TRIANGLES);
    glVertex2f(31,49); glVertex2f(10,40); glVertex2f(55,40); glEnd();

    glColor3ub(62, 128, 42);
    glBegin(GL_TRIANGLES);
    glVertex2f(53,64); glVertex2f(33,40); glVertex2f(85,40); glEnd();

    glColor3ub(78, 148, 50);
    glBegin(GL_TRIANGLES);
    glVertex2f(50,51); glVertex2f(36,40); glVertex2f(65,40); glEnd();

    glColor3ub(48, 108, 32);
    glBegin(GL_TRIANGLES);
    glVertex2f(62,60); glVertex2f(50,40); glVertex2f(75,40); glEnd();

    glColor3ub(95, 165, 58);
    glBegin(GL_TRIANGLES);
    glVertex2f(80,60); glVertex2f(60,40); glVertex2f(95,40); glEnd();

    glColor3ub(108, 178, 64);
    glBegin(GL_TRIANGLES);
    glVertex2f(93,52); glVertex2f(73,40); glVertex2f(120,40); glEnd();
}

/* ================================================================
   Trees
   ================================================================ */
static void drawSpringTrees()
{
    const unsigned char tR = 92, tG = 60, tB = 28;

    glColor3ub(242, 158, 188); circleS(0,39,5);
    glColor3ub(255, 192, 210); circleS(-0.8f,41.0f,2.5f);
    glColor3ub(tR,tG,tB);
    glBegin(GL_TRIANGLES); glVertex2f(0,39); glVertex2f(-1,32); glVertex2f(1,32); glEnd();

    glColor3ub(235, 148, 182); circleS(10,37,4.5f);
    glColor3ub(255, 192, 210); circleS(9.2f,38.8f,2.0f);
    glColor3ub(tR,tG,tB);
    glBegin(GL_TRIANGLES); glVertex2f(10,37); glVertex2f(9,30); glVertex2f(11,30); glEnd();

    glColor3ub(242, 158, 188); circleS(15,13,4.5f);
    glColor3ub(255, 192, 210); circleS(14.2f,14.8f,2.0f);
    glColor3ub(tR,tG,tB);
    glBegin(GL_TRIANGLES); glVertex2f(15,13); glVertex2f(14,8); glVertex2f(16,8); glEnd();

    glColor3ub(228, 132, 168); circleS(90,39,8);
    glColor3ub(248, 178, 205); circleS(88.5f,43.0f,4.0f);
    glColor3ub(tR,tG,tB);
    glBegin(GL_TRIANGLES); glVertex2f(90,42); glVertex2f(91,35); glVertex2f(89,35); glEnd();

    glColor3ub(235, 148, 182); circleS(90,31,6);
    glColor3ub(255, 192, 210); circleS(89.2f,33.5f,2.8f);
    glColor3ub(tR,tG,tB);
    glBegin(GL_TRIANGLES); glVertex2f(90,33); glVertex2f(91,22); glVertex2f(89,22); glEnd();

    glColor3ub(242, 158, 188); circleS(23,10,4.5f);
    glColor3ub(255, 192, 210); circleS(22.2f,11.8f,2.0f);
    glColor3ub(tR,tG,tB);
    glBegin(GL_TRIANGLES); glVertex2f(23,10); glVertex2f(22,5); glVertex2f(21,5); glEnd();

    glColor3ub(235, 148, 182); circleS(30,37,4.5f);
    glColor3ub(255, 192, 210); circleS(29.2f,38.8f,2.0f);
    glColor3ub(tR,tG,tB);
    glBegin(GL_TRIANGLES); glVertex2f(30,37); glVertex2f(29,30); glVertex2f(31,30); glEnd();

    /* TT-01 */
    glColor3ub(tR,tG,tB);
    glBegin(GL_QUADS);
    glVertex2f(4.8f,9);glVertex2f(6.8f,9);glVertex2f(6.8f,15);glVertex2f(4.8f,15);glEnd();
    glColor3ub(62,148,28);  glBegin(GL_TRIANGLES);glVertex2f(5,25);glVertex2f(-4,15);glVertex2f(14,15);glEnd();
    glColor3ub(78,172,38);  glBegin(GL_TRIANGLES);glVertex2f(5,30);glVertex2f(-2,20);glVertex2f(12,20);glEnd();
    glColor3ub(96,195,50);  glBegin(GL_TRIANGLES);glVertex2f(5,35);glVertex2f(0,25);glVertex2f(10,25);glEnd();
    glColor3ub(115,215,62); glBegin(GL_TRIANGLES);glVertex2f(5,40);glVertex2f(1.5f,30);glVertex2f(8.5f,30);glEnd();

    /* TT-02 */
    glColor3ub(tR,tG,tB);
    glBegin(GL_QUADS);
    glVertex2f(14.6f,23);glVertex2f(15.4f,23);glVertex2f(15.4f,25);glVertex2f(14.6f,25);glEnd();
    glColor3ub(62,148,28);  glBegin(GL_TRIANGLES);glVertex2f(15,31);glVertex2f(10,25);glVertex2f(20,25);glEnd();
    glColor3ub(78,172,38);  glBegin(GL_TRIANGLES);glVertex2f(15,34);glVertex2f(11,28);glVertex2f(19,28);glEnd();
    glColor3ub(96,195,50);  glBegin(GL_TRIANGLES);glVertex2f(15,37);glVertex2f(12,31);glVertex2f(18,31);glEnd();
    glColor3ub(115,215,62); glBegin(GL_TRIANGLES);glVertex2f(15,40);glVertex2f(13,34);glVertex2f(17,34);glEnd();

    /* TT-03 */
    glColor3ub(tR,tG,tB);
    glBegin(GL_QUADS);
    glVertex2f(22,19);glVertex2f(23.5f,19);glVertex2f(23.5f,24);glVertex2f(22,24);glEnd();
    glColor3ub(62,148,28);  glBegin(GL_TRIANGLES);glVertex2f(22.75f,30);glVertex2f(17,22);glVertex2f(28.5f,22);glEnd();
    glColor3ub(78,172,38);  glBegin(GL_TRIANGLES);glVertex2f(22.75f,33);glVertex2f(18,25);glVertex2f(27.5f,25);glEnd();
    glColor3ub(96,195,50);  glBegin(GL_TRIANGLES);glVertex2f(22.75f,36);glVertex2f(19,28);glVertex2f(26.5f,28);glEnd();
    glColor3ub(115,215,62); glBegin(GL_TRIANGLES);glVertex2f(22.75f,39);glVertex2f(20,31);glVertex2f(25.5f,31);glEnd();

    /* TT-04 */
    glColor3ub(tR,tG,tB);
    glBegin(GL_QUADS);
    glVertex2f(42,29);glVertex2f(43.5f,29);glVertex2f(43.5f,34);glVertex2f(42,34);glEnd();
    glColor3ub(62,148,28);  glBegin(GL_TRIANGLES);glVertex2f(42.75f,40);glVertex2f(37,32);glVertex2f(48.5f,32);glEnd();
    glColor3ub(78,172,38);  glBegin(GL_TRIANGLES);glVertex2f(42.75f,43);glVertex2f(38,35);glVertex2f(47.5f,35);glEnd();
    glColor3ub(96,195,50);  glBegin(GL_TRIANGLES);glVertex2f(42.75f,46);glVertex2f(39,38);glVertex2f(46.5f,38);glEnd();
    glColor3ub(115,215,62); glBegin(GL_TRIANGLES);glVertex2f(42.75f,49);glVertex2f(40,41);glVertex2f(45.5f,41);glEnd();

    /* TT-05 */
    glColor3ub(tR,tG,tB);
    glBegin(GL_QUADS);
    glVertex2f(79.25f,21);glVertex2f(80.75f,21);glVertex2f(80.75f,26);glVertex2f(79.25f,26);glEnd();
    glColor3ub(62,148,28);  glBegin(GL_TRIANGLES);glVertex2f(80,32);glVertex2f(74.25f,24);glVertex2f(85.75f,24);glEnd();
    glColor3ub(78,172,38);  glBegin(GL_TRIANGLES);glVertex2f(80,35);glVertex2f(75.25f,27);glVertex2f(84.75f,27);glEnd();
    glColor3ub(96,195,50);  glBegin(GL_TRIANGLES);glVertex2f(80,38);glVertex2f(76.25f,30);glVertex2f(83.75f,30);glEnd();
    glColor3ub(115,215,62); glBegin(GL_TRIANGLES);glVertex2f(80,41);glVertex2f(77.25f,33);glVertex2f(82.75f,33);glEnd();

    /* TT-06 */
    glColor3ub(tR,tG,tB);
    glBegin(GL_QUADS);
    glVertex2f(49.25f,25);glVertex2f(50.75f,25);glVertex2f(50.75f,30);glVertex2f(49.25f,30);glEnd();
    glColor3ub(62,148,28);  glBegin(GL_TRIANGLES);glVertex2f(50,36);glVertex2f(44.25f,28);glVertex2f(55.75f,28);glEnd();
    glColor3ub(78,172,38);  glBegin(GL_TRIANGLES);glVertex2f(50,39);glVertex2f(45.25f,31);glVertex2f(54.75f,31);glEnd();
    glColor3ub(96,195,50);  glBegin(GL_TRIANGLES);glVertex2f(50,42);glVertex2f(46.25f,34);glVertex2f(53.75f,34);glEnd();
    glColor3ub(115,215,62); glBegin(GL_TRIANGLES);glVertex2f(50,45);glVertex2f(47.25f,37);glVertex2f(52.75f,37);glEnd();

    /* TT-07 */
    glColor3ub(tR,tG,tB);
    glBegin(GL_QUADS);
    glVertex2f(94.8f,-5);glVertex2f(96.8f,-5);glVertex2f(96.8f,1);glVertex2f(94.8f,1);glEnd();
    glColor3ub(62,148,28);  glBegin(GL_TRIANGLES);glVertex2f(95,11);glVertex2f(86,1);glVertex2f(104,1);glEnd();
    glColor3ub(78,172,38);  glBegin(GL_TRIANGLES);glVertex2f(95,16);glVertex2f(88,6);glVertex2f(102,6);glEnd();
    glColor3ub(96,195,50);  glBegin(GL_TRIANGLES);glVertex2f(95,21);glVertex2f(90,11);glVertex2f(100,11);glEnd();
    glColor3ub(115,215,62); glBegin(GL_TRIANGLES);glVertex2f(95,26);glVertex2f(91.5f,16);glVertex2f(98.5f,16);glEnd();
}

/* ================================================================
   Flowers — roadside at y=15.3, drooping leaves
   ================================================================ */
struct FlowerDef { float x, y; unsigned char r, g, b; };

static void drawSingleFlower(float bx, float by, float sway,
                              unsigned char fr, unsigned char fg,
                              unsigned char fb, float stemH, float petalR)
{
    glPushMatrix();
        glTranslatef(bx, by, 0.0f);
        glRotatef(sway, 0.0f, 0.0f, 1.0f);

        /* Stem */
        glColor3ub(58, 142, 42);
        glLineWidth(1.6f);
        glBegin(GL_LINES);
        glVertex2f(0.0f, 0.0f);
        glVertex2f(0.0f, stemH);
        glEnd();
        glLineWidth(1.0f);

        /* Left leaf — droops outward and downward */
        glColor3ub(72, 168, 52);
        glBegin(GL_TRIANGLES);
        glVertex2f( 0.0f, stemH * 0.50f);
        glVertex2f(-2.0f, stemH * 0.44f);
        glVertex2f(-1.5f, stemH * 0.36f);
        glEnd();

        /* Right leaf — droops outward and downward */
        glBegin(GL_TRIANGLES);
        glVertex2f( 0.0f, stemH * 0.50f);
        glVertex2f( 2.0f, stemH * 0.44f);
        glVertex2f( 1.5f, stemH * 0.36f);
        glEnd();

        /* Leaf veins — GL_LINES */
        glColor3ub(48, 130, 35);
        glLineWidth(0.8f);
        glBegin(GL_LINES);
        glVertex2f( 0.0f, stemH * 0.50f);
        glVertex2f(-1.8f, stemH * 0.42f);
        glVertex2f( 0.0f, stemH * 0.50f);
        glVertex2f( 1.8f, stemH * 0.42f);
        glEnd();
        glLineWidth(1.0f);

        /* 5 petals */
        float topY = stemH;
        for(int p = 0; p < 5; p++)
        {
            float pa = p * 72.0f * PI / 180.0f;
            float px = petalR * cosf(pa);
            float py = petalR * sinf(pa);
            glColor3ub(fr, fg, fb);
            ellipseS(px, topY + py, petalR * 0.72f, petalR * 0.42f);
        }

        /* Yellow centre */
        glColor3ub(255, 218, 40);
        circleS(0.0f, topY, petalR * 0.42f);

        /* Centre dot */
        glColor3ub(210, 155, 20);
        circleS(0.0f, topY, petalR * 0.18f);

    glPopMatrix();
}

static void drawFlowers()
{
    static FlowerDef fd[FLOWER_COUNT] = {
        //{  4.0f, 15.3f,  255, 105, 180},
        //{ 14.0f, 15.3f,  255, 180,  60},
        { 26.0f, 15.3f,  140, 100, 255},
        { 48.0f, 15.3f,  255,  80,  80},
        { 62.0f, 15.3f,  255, 200,  80},
        { 76.0f, 15.3f,  180, 100, 255},
        { 86.0f, 15.3f,  255, 130, 160},
        //{ 95.0f, 15.3f,  100, 200, 255},
    };

    for(int i = 0; i < FLOWER_COUNT; i++)
    {
        drawSingleFlower(fd[i].x, fd[i].y,
                         sp_flowerSway[i],
                         fd[i].r, fd[i].g, fd[i].b,
                         3.2f + (i % 3) * 0.4f,
                         0.75f + (i % 2) * 0.18f);
    }
}

/* ================================================================
   Bushes
   ================================================================ */
static void drawSpringBushes()
{
    glColor3ub(82, 168, 48);  circleS(10, 2, 8);
    glColor3ub(55, 128, 30);  circleS(0,  1, 5);
    glColor3ub(108,188, 58);  circleS(19, 0, 4);
    glColor3ub(82, 168, 48);  circleS(70, 2, 8);
    glColor3ub(55, 128, 30);  circleS(60, 1, 5);
    glColor3ub(108,188, 58);  circleS(79, 0, 4);
    glColor3ub(55, 128, 30);  circleS(87, 0, 6);
    glColor3ub(108,188, 58);  circleS(98, 0, 7);

    float bx[] = {6,10,14, 4,68,72,76,64,80,88,94,100};
    float by[] = {5, 6, 4, 2, 5, 6, 3, 2, 3, 4,  4,  4};
    for(int i = 0; i < 12; i++)
    {
        glColor3ub(255, 182, 210);
        circleS(bx[i], by[i], 0.6f);
    }
}

/* ================================================================
   Ground
   ================================================================ */
static void drawSpringGround()
{
    glColor3ub(100, 195, 58);
    glBegin(GL_POLYGON);
    glVertex2f(-2,28);glVertex2f(20,28);
    glVertex2f(100,30);glVertex2f(100,40);glVertex2f(-2,40);
    glEnd();

    glColor3ub(118, 210, 68);
    glBegin(GL_POLYGON);
    glVertex2f(-2,15);glVertex2f(24,15);
    glVertex2f(100,15);glVertex2f(100,30);
    glVertex2f(20,28);glVertex2f(-2,28);
    glEnd();

    glColor3ub(135, 222, 78);
    glBegin(GL_QUADS);
    glVertex2f(-2,12);glVertex2f(100,12);
    glVertex2f(100,-2);glVertex2f(-2,-2);
    glEnd();

    float wx[] = {25, 32, 38, 52, 58, 72, 78, 85};
    float wy[] = {16, 18, 15, 17, 16, 18, 15, 17};
    unsigned char wc[][3] = {
        {255, 80, 80},{255,200, 40},{180, 80,255},
        {255,120,180},{ 80,200,255},{255,160, 40},
        {140,255,100},{255, 80,160}
    };
    for(int i = 0; i < 8; i++)
    {
        glColor3ub(wc[i][0], wc[i][1], wc[i][2]);
        circleS(wx[i], wy[i], 0.55f);
    }
}

/* ================================================================
   Road
   ================================================================ */
static void drawSpringRoad()
{
    glColor3ub(82, 82, 88);
    glBegin(GL_QUADS);
    glVertex2f(-2,12);glVertex2f(100,12);
    glVertex2f(100,15);glVertex2f(-2,15);
    glEnd();

    glColor3ub(195, 200, 205);
    glLineWidth(1.0f);
    glBegin(GL_LINES);
    glVertex2f(-2, 12.25f); glVertex2f(100, 12.25f);
    glVertex2f(-2, 14.75f); glVertex2f(100, 14.75f);
    glEnd();

    glColor3ub(255, 218, 40);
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
   Houses
   ================================================================ */
static void drawSpringHouses()
{
    /* ===== House-01 ===== */
    glColor3ub(248, 235, 210);
    glBegin(GL_POLYGON);
    glVertex2f(31,26);glVertex2f(31,31);glVertex2f(35,34);
    glVertex2f(39,31);glVertex2f(39,26);
    glEnd();

    glColor3ub(225, 210, 188);
    glBegin(GL_QUADS);
    glVertex2f(31,26);glVertex2f(29,28);glVertex2f(29,31);glVertex2f(31,31);
    glEnd();

    glColor3ub(148, 215, 242);
    glBegin(GL_QUADS);
    glVertex2f(32,27.5f);glVertex2f(34,27.5f);glVertex2f(34,29.5f);glVertex2f(32,29.5f);
    glVertex2f(36,27.5f);glVertex2f(38,27.5f);glVertex2f(38,29.5f);glVertex2f(36,29.5f);
    glEnd();

    glColor3ub(88, 68, 42);
    glBegin(GL_LINE_LOOP);
    glVertex2f(32,27.5f);glVertex2f(34,27.5f);glVertex2f(34,29.5f);glVertex2f(32,29.5f);
    glEnd();
    glBegin(GL_LINE_LOOP);
    glVertex2f(36,27.5f);glVertex2f(38,27.5f);glVertex2f(38,29.5f);glVertex2f(36,29.5f);
    glEnd();

    glBegin(GL_LINES);
    glVertex2f(33,27.5f);glVertex2f(33,29.5f);
    glVertex2f(32,28.5f);glVertex2f(34,28.5f);
    glVertex2f(37,27.5f);glVertex2f(37,29.5f);
    glVertex2f(36,28.5f);glVertex2f(38,28.5f);
    glEnd();

    glColor3ub(195, 88, 65);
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
    glColor3ub(255, 218, 215);
    glBegin(GL_POLYGON);
    glVertex2f(54,26);glVertex2f(62,26);glVertex2f(62,33);
    glVertex2f(58,37);glVertex2f(54,33);
    glEnd();

    glColor3ub(205, 235, 205);
    glBegin(GL_QUADS);
    glVertex2f(62,26);glVertex2f(73,26);glVertex2f(73,33);glVertex2f(62,33);
    glEnd();

    glColor3ub(148, 215, 242);
    glBegin(GL_QUADS);
    glVertex2f(64,28);glVertex2f(66.5f,28);glVertex2f(66.5f,31);glVertex2f(64,31);
    glVertex2f(68.5f,28);glVertex2f(71,28);glVertex2f(71,31);glVertex2f(68.5f,31);
    glEnd();

    glColor3ub(88,68,42);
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

    glColor3ub(195, 88, 118);
    glBegin(GL_QUADS);
    glVertex2f(62,33);glVertex2f(74,33);glVertex2f(71,37);glVertex2f(58,37);
    glEnd();

    glColor3ub(210, 175, 235);
    glBegin(GL_POLYGON);
    glVertex2f(65,36);glVertex2f(67,35);glVertex2f(69,36);
    glVertex2f(69,42);glVertex2f(65,42);
    glEnd();

    glColor3ub(255, 212, 55);
    glBegin(GL_TRIANGLES);
    glVertex2f(64,42);glVertex2f(70,42);glVertex2f(67,46);
    glEnd();

    glColor3ub(135, 82, 38);
    glBegin(GL_QUADS);
    glVertex2f(57,26.1f);glVertex2f(59,26.1f);glVertex2f(59,31);glVertex2f(57,31);
    glEnd();

    /* ===== House-03 ===== */
    glColor3ub(232, 218, 188);
    glBegin(GL_QUADS);
    glVertex2f(50,20);glVertex2f(50,26);glVertex2f(60,26);glVertex2f(60,20);
    glEnd();

    glColor3ub(215, 105, 78);
    glBegin(GL_QUADS);
    glVertex2f(49,26);glVertex2f(60,26);glVertex2f(65,30);glVertex2f(52,30);
    glEnd();

    glColor3ub(255, 228, 120);
    glBegin(GL_POLYGON);
    glVertex2f(60,26);glVertex2f(65,30);glVertex2f(70,26);
    glVertex2f(70,21);glVertex2f(60,20);
    glEnd();

    glColor3ub(42, 158, 145);
    glBegin(GL_QUADS);
    glVertex2f(53,20);glVertex2f(57,20);glVertex2f(57,25);glVertex2f(53,25);
    glEnd();

    glColor3ub(148, 215, 242);
    glBegin(GL_QUADS);
    glVertex2f(63,22);glVertex2f(67,22);glVertex2f(67,26);glVertex2f(63,26);
    glEnd();

    glColor3ub(88,68,42);
    glBegin(GL_LINE_LOOP);
    glVertex2f(63,22);glVertex2f(67,22);glVertex2f(67,26);glVertex2f(63,26);
    glEnd();
    glBegin(GL_LINES);
    glVertex2f(65,22);glVertex2f(65,26);
    glVertex2f(63,24);glVertex2f(67,24);
    glEnd();
}

/* ================================================================
   Butterfly
   ================================================================ */
static void drawButterfly(float bx, float by, float wingA,
                           unsigned char wr, unsigned char wg, unsigned char wb)
{
    glPushMatrix();
    glTranslatef(bx, by, 0.0f);

    glPushMatrix();
        glRotatef( wingA, 0.0f, 0.0f, 1.0f);
        glColor3ub(wr, wg, wb);
        ellipseS(-1.5f, 0.8f, 2.2f, 1.1f);
        glColor3ub(255, 255, 200);
        circleS(-1.8f, 0.9f, 0.28f);
    glPopMatrix();

    glPushMatrix();
        glRotatef(-wingA, 0.0f, 0.0f, 1.0f);
        glColor3ub(wr, wg, wb);
        ellipseS( 1.5f, 0.8f, 2.2f, 1.1f);
        glColor3ub(255, 255, 200);
        circleS( 1.8f, 0.9f, 0.28f);
    glPopMatrix();

    unsigned char lr = (unsigned char)(wr * 0.8f);
    unsigned char lg = (unsigned char)(wg * 0.8f);
    unsigned char lb = (unsigned char)(wb * 0.8f);
    glColor3ub(lr, lg, lb);
    ellipseS(-1.2f, -0.7f, 1.6f, 0.75f);
    ellipseS( 1.2f, -0.7f, 1.6f, 0.75f);

    glColor3ub(38, 28, 18);
    glLineWidth(1.5f);
    glBegin(GL_LINES);
    glVertex2f(0.0f, -1.2f);
    glVertex2f(0.0f,  1.2f);
    glEnd();
    glLineWidth(1.0f);

    glBegin(GL_LINE_LOOP);
    glVertex2f( 0.0f,  1.2f);
    glVertex2f(-0.8f,  2.4f);
    glVertex2f(-0.9f,  2.6f);
    glEnd();
    glBegin(GL_LINE_LOOP);
    glVertex2f(0.0f,  1.2f);
    glVertex2f(0.8f,  2.4f);
    glVertex2f(0.9f,  2.6f);
    glEnd();

    glPopMatrix();
}

static void drawAllButterflies()
{
    unsigned char bfCols[4][3] = {
        {255, 120,  50},
        {160,  80, 220},
        {255, 200,  40},
        { 80, 195, 255},
    };
    for(int i = 0; i < BUTTERFLY_COUNT; i++)
        drawButterfly(sp_bfX[i], sp_bfY[i],
                      sp_bfWingAngle[i],
                      bfCols[i][0], bfCols[i][1], bfCols[i][2]);
}

/* ================================================================
   Blossom petals
   ================================================================ */
static void drawBlossomPetals()
{
    for(int i = 0; i < PETAL_COUNT; i++)
    {
        glPushMatrix();
            glTranslatef(sp_petalX[i], sp_petalY[i], 0.0f);
            glRotatef(sp_petalAngle[i], 0.0f, 0.0f, 1.0f);
            if(i % 3 == 0)      glColor3ub(255, 182, 210);
            else if(i % 3 == 1) glColor3ub(255, 155, 190);
            else                glColor3ub(245, 210, 228);
            ellipseS(0.0f, 0.0f, 0.55f, 0.28f);
        glPopMatrix();
    }
}

/* ================================================================
   Master call
   ================================================================ */
void drawSpringScene()
{
    if(!sp_petalInit) initSpring();

    drawSpringSky();
    drawRainbow();
    drawSpringSun();
    drawSpringCloud(sp_cloud1X, 63.0f);
    drawSpringCloud(sp_cloud2X, 60.5f);
    drawSpringHills();
    drawSpringGround();
    drawSpringRoad();
    drawSpringTrees();
    drawSpringHouses();
    drawSpringBushes();
    drawFlowers();
    drawAllButterflies();
    drawBlossomPetals();
}
