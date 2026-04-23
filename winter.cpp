/*  ================================================================
    WINTER SEASON — REDESIGNED
    Atmosphere : deep twilight-blue sky, moonlight glow,
                 aurora-tinted horizon, frozen ground
    Animations :  falling snow particles     (2D Animation)
                  large spinning snowflakes  (2D Animation + 2D Rotation)
                  rising chimney smoke       (2D Animation – GL_LINE_LOOP)
    Primitives :  GL_QUADS  GL_TRIANGLES  GL_POLYGON  GL_LINES
                  GL_LINE_LOOP   Circle-by-GL_POLYGON
    ================================================================ */


#include "winter.h"
#include <GL/glut.h>
#include <math.h>
#include <stdlib.h>

#define PI 3.14159265f

/* ================================================================
   Animation state
   ================================================================ */
#define SNOW_COUNT  140
#define FLAKE_COUNT   7
#define SMOKE_COUNT   6

static float w_snowX[SNOW_COUNT];
static float w_snowY[SNOW_COUNT];
static float w_snowR[SNOW_COUNT];
static float w_snowSpd[SNOW_COUNT];
static bool  w_snowInit = false;

static float w_flakeX[FLAKE_COUNT];
static float w_flakeY[FLAKE_COUNT];
static float w_flakeAngle[FLAKE_COUNT];
static float w_flakeSpd[FLAKE_COUNT];
static float w_flakeRot[FLAKE_COUNT];

static float w_smokeY[SMOKE_COUNT];
static float w_smokeR[SMOKE_COUNT];
static float w_smokeX[SMOKE_COUNT];

/* ================================================================
   Helpers
   ================================================================ */
static void circleW(float cx, float cy, float r)
{
    glBegin(GL_POLYGON);
    for(int i = 0; i < 64; i++)
    {
        float a = 2.0f * PI * (float)i / 64.0f;
        glVertex2f(cx + r * cosf(a), cy + r * sinf(a));
    }
    glEnd();
}

static void ellipseW(float cx, float cy, float rx, float ry)
{
    glBegin(GL_POLYGON);
    for(int i = 0; i < 64; i++)
    {
        float a = 2.0f * PI * (float)i / 64.0f;
        glVertex2f(cx + rx * cosf(a), cy + ry * sinf(a));
    }
    glEnd();
}

/* ================================================================
   6-pointed snowflake via GL_LINES
   ================================================================ */
static void drawFlakeShape(float size)
{
    glLineWidth(1.5f);
    glBegin(GL_LINES);
    for(int arm = 0; arm < 6; arm++)
    {
        float a  = (float)arm * 60.0f * PI / 180.0f;
        float ex = size * cosf(a);
        float ey = size * sinf(a);

        glVertex2f(0.0f, 0.0f);
        glVertex2f(ex, ey);

        float bx  = 0.6f * ex,  by2 = 0.6f * ey;
        float ba1 = a + 45.0f * PI / 180.0f;
        float ba2 = a - 45.0f * PI / 180.0f;
        float bl  = size * 0.32f;

        glVertex2f(bx, by2);
        glVertex2f(bx + bl * cosf(ba1), by2 + bl * sinf(ba1));
        glVertex2f(bx, by2);
        glVertex2f(bx + bl * cosf(ba2), by2 + bl * sinf(ba2));
    }
    glEnd();
    glLineWidth(1.0f);
}

/* ================================================================
   Init
   ================================================================ */
static void initWinter()
{
    for(int i = 0; i < SNOW_COUNT; i++)
    {
        w_snowX[i]   = -2.0f + (float)(rand() % 102);
        w_snowY[i]   = 13.0f + (float)(rand() % 56);
        w_snowR[i]   = 0.22f + (float)(rand() % 3) * 0.12f;
        w_snowSpd[i] = 0.10f + (float)(rand() % 4) * 0.06f;
    }

    for(int i = 0; i < FLAKE_COUNT; i++)
    {
        w_flakeX[i]     = 5.0f  + (float)(rand() % 90);
        w_flakeY[i]     = 20.0f + (float)(rand() % 40);
        w_flakeAngle[i] = (float)(rand() % 360);
        w_flakeSpd[i]   = 0.07f + (float)(rand() % 3) * 0.04f;
        w_flakeRot[i]   = 0.4f  + (float)(rand() % 4) * 0.2f;
    }

    for(int i = 0; i < SMOKE_COUNT; i++)
    {
        w_smokeY[i] = 33.0f + (float)i * 2.2f;
        w_smokeR[i] = 0.5f  + (float)i * 0.28f;
        w_smokeX[i] = 0.0f;
    }

    w_snowInit = true;
}

/* ================================================================
   Update
   ================================================================ */
void updateWinterAnimation()
{
    if(!w_snowInit) initWinter();

    for(int i = 0; i < SNOW_COUNT; i++)
    {
        w_snowY[i] -= w_snowSpd[i];
        w_snowX[i] += sinf(w_snowY[i] * 0.18f) * 0.04f;
        if(w_snowY[i] < 12.0f)
        {
            w_snowY[i] = 65.0f + (float)(rand() % 6);
            w_snowX[i] = -2.0f + (float)(rand() % 102);
        }
    }

    for(int i = 0; i < FLAKE_COUNT; i++)
    {
        w_flakeY[i]     -= w_flakeSpd[i];
        w_flakeAngle[i] += w_flakeRot[i];
        if(w_flakeAngle[i] >= 360.0f) w_flakeAngle[i] -= 360.0f;
        w_flakeX[i] += sinf(w_flakeY[i] * 0.12f) * 0.06f;
        if(w_flakeY[i] < 12.0f)
        {
            w_flakeY[i] = 64.0f + (float)(rand() % 5);
            w_flakeX[i] = 5.0f  + (float)(rand() % 90);
        }
    }

    for(int i = 0; i < SMOKE_COUNT; i++)
    {
        w_smokeY[i] += 0.028f;
        w_smokeR[i] += 0.008f;
        w_smokeX[i] += (i % 2 == 0) ? 0.006f : -0.005f;
        if(w_smokeY[i] > 44.0f || w_smokeR[i] > 2.5f)
        {
            w_smokeY[i] = 33.0f + (float)(rand() % 2);
            w_smokeR[i] = 0.45f;
            w_smokeX[i] = 0.0f;
        }
    }
}

/* ================================================================
   Sky — deep twilight blue → near-black midnight at zenith
         aurora-green tint bleeds into horizon
   ================================================================ */
static void drawWinterSky()
{
    /* Main sky gradient — deep cold twilight */
    glBegin(GL_QUADS);
        glColor3ub(62,  88, 128);   /* horizon: deep twilight blue  */
        glVertex2f(-2,  40);
        glVertex2f(100, 40);
        glColor3ub(12,  18,  42);   /* zenith:  near-midnight navy  */
        glVertex2f(100, 80);
        glVertex2f(-2,  80);
    glEnd();

    /* Aurora hint — pale blue-green shimmer near horizon */
    glBegin(GL_QUADS);
        glColor3ub(38, 88, 108);
        glVertex2f(-2,  40);
        glVertex2f(100, 40);
        glColor3ub(18, 58,  88);
        glVertex2f(100, 48);
        glVertex2f(-2,  48);
    glEnd();

    /* Stars — tiny white GL_POLYGON dots scattered in upper sky */
    float starX[] = {5,12,22,35,48,58,68,75,82,92,
                     8,18,30,45,55,65,78,88,15,60};
    float starY[] = {72,68,74,70,75,65,72,68,74,70,
                     62,66,63,68,60,64,66,62,58,58};
    for(int i = 0; i < 20; i++)
    {
        glColor3ub(220, 232, 255);
        circleW(starX[i], starY[i], 0.28f);
    }
}

/* ================================================================
   Moon + moonlight glow — replaces sun for night winter feel
   ================================================================ */
static void drawWinterMoon()
{
    /* Outer moonlight halo */
    glColor3ub(48, 68, 108);
    circleW(82.0f, 62.0f, 9.5f);

    /* Mid silver-blue glow */
    glColor3ub(88, 118, 168);
    circleW(82.0f, 62.0f, 7.2f);

    /* Inner cold glow */
    glColor3ub(148, 178, 215);
    circleW(82.0f, 62.0f, 5.0f);

    /* Moon disc — pale silver-white */
    glColor3ub(215, 228, 245);
    circleW(82.0f, 62.0f, 3.8f);

    /* Bright white core */
    glColor3ub(242, 248, 255);
    circleW(82.0f, 62.0f, 2.5f);

    /* Moon crater shadow — GL_POLYGON dark patch */
    glColor3ub(195, 212, 235);
    circleW(83.5f, 63.2f, 1.0f);
    glColor3ub(185, 202, 228);
    circleW(80.8f, 61.0f, 0.65f);

    /* Moonbeam rays — faint icy GL_LINES */
    glColor3ub(78, 105, 155);
    glLineWidth(0.8f);
    glBegin(GL_LINES);
    for(int i = 0; i < 8; i++)
    {
        float a = (float)i * 45.0f * PI / 180.0f;
        glVertex2f(82.0f + 5.5f * cosf(a), 62.0f + 5.5f * sinf(a));
        glVertex2f(82.0f + 8.8f * cosf(a), 62.0f + 8.8f * sinf(a));
    }
    glEnd();
    glLineWidth(1.0f);
}


/* ================================================================
   Hills — deep blue-grey frozen bases, crisp bright snow caps
   ================================================================ */
static void drawWinterHills()
{
    /* Deep frozen blue-grey bases */
    glColor3ub(28, 35, 48);
    glBegin(GL_TRIANGLES);
    glVertex2f(5,60); glVertex2f(-20,43); glVertex2f(25,43); glEnd();

    glColor3ub(32, 40, 52);
    glBegin(GL_TRIANGLES);
    glVertex2f(4,50); glVertex2f(-10,40); glVertex2f(25,40); glEnd();

    glColor3ub(35, 44, 58);
    glBegin(GL_TRIANGLES);
    glVertex2f(31,49); glVertex2f(10,40); glVertex2f(55,40); glEnd();

    glColor3ub(25, 32, 45);
    glBegin(GL_TRIANGLES);
    glVertex2f(53,64); glVertex2f(33,40); glVertex2f(85,40); glEnd();

    glColor3ub(30, 38, 52);
    glBegin(GL_TRIANGLES);
    glVertex2f(50,51); glVertex2f(36,40); glVertex2f(65,40); glEnd();

    glColor3ub(20, 28, 40);
    glBegin(GL_TRIANGLES);
    glVertex2f(62,60); glVertex2f(50,40); glVertex2f(75,40); glEnd();

    glColor3ub(38, 48, 62);
    glBegin(GL_TRIANGLES);
    glVertex2f(80,60); glVertex2f(60,40); glVertex2f(95,40); glEnd();

    glColor3ub(42, 52, 68);
    glBegin(GL_TRIANGLES);
    glVertex2f(93,52); glVertex2f(73,40); glVertex2f(120,40); glEnd();

    /* Snow caps — bright moonlit white-blue */
    glColor3ub(205, 222, 242);
    glBegin(GL_TRIANGLES);
    glVertex2f(5,60); glVertex2f(-3,50); glVertex2f(13,50); glEnd();

    glColor3ub(198, 215, 238);
    glBegin(GL_TRIANGLES);
    glVertex2f(4,50); glVertex2f(-3,44); glVertex2f(11,44); glEnd();

    glColor3ub(202, 218, 240);
    glBegin(GL_TRIANGLES);
    glVertex2f(31,49); glVertex2f(22,43); glVertex2f(40,43); glEnd();

    glColor3ub(195, 212, 235);
    glBegin(GL_TRIANGLES);
    glVertex2f(53,64); glVertex2f(42,50); glVertex2f(64,50); glEnd();

    glColor3ub(200, 218, 238);
    glBegin(GL_TRIANGLES);
    glVertex2f(50,51); glVertex2f(42,44); glVertex2f(58,44); glEnd();

    glColor3ub(188, 208, 232);
    glBegin(GL_TRIANGLES);
    glVertex2f(62,60); glVertex2f(54,48); glVertex2f(70,48); glEnd();

    glColor3ub(208, 222, 242);
    glBegin(GL_TRIANGLES);
    glVertex2f(80,60); glVertex2f(68,48); glVertex2f(90,48); glEnd();

    glColor3ub(198, 215, 238);
    glBegin(GL_TRIANGLES);
    glVertex2f(93,52); glVertex2f(83,44); glVertex2f(104,44); glEnd();
}

/* ================================================================
   Trees — near-black frozen trunks, deep blue-green boughs,
           bright moonlit snow caps
   ================================================================ */
static void drawWinterTrees()
{
    /* Very dark frozen trunk */
    const unsigned char tR = 32, tG = 25, tB = 18;

    /* Circle Trees */
    glColor3ub(18, 38, 28);  circleW(0,39,5);
    glColor3ub(198,218,240); circleW(-0.5f,41.5f,2.2f);
    glColor3ub(tR,tG,tB);
    glBegin(GL_TRIANGLES); glVertex2f(0,39); glVertex2f(-1,32); glVertex2f(1,32); glEnd();

    glColor3ub(18, 38, 28);  circleW(10,37,4.5f);
    glColor3ub(198,218,240); circleW(9.5f,39.0f,2.0f);
    glColor3ub(tR,tG,tB);
    glBegin(GL_TRIANGLES); glVertex2f(10,37); glVertex2f(9,30); glVertex2f(11,30); glEnd();

    glColor3ub(18, 38, 28);  circleW(15,13,4.5f);
    glColor3ub(198,218,240); circleW(14.5f,15.0f,2.0f);
    glColor3ub(tR,tG,tB);
    glBegin(GL_TRIANGLES); glVertex2f(15,13); glVertex2f(14,8); glVertex2f(16,8); glEnd();

    glColor3ub(12, 28, 22);  circleW(90,39,8);
    glColor3ub(198,218,240); circleW(89.0f,43.5f,3.8f);
    glColor3ub(tR,tG,tB);
    glBegin(GL_TRIANGLES); glVertex2f(90,42); glVertex2f(91,35); glVertex2f(89,35); glEnd();

    glColor3ub(15, 32, 25);  circleW(90,31,6);
    glColor3ub(198,218,240); circleW(89.5f,34.0f,2.8f);
    glColor3ub(tR,tG,tB);
    glBegin(GL_TRIANGLES); glVertex2f(90,33); glVertex2f(91,22); glVertex2f(89,22); glEnd();

    glColor3ub(18, 38, 28);  circleW(23,10,4.5f);
    glColor3ub(198,218,240); circleW(22.5f,12.0f,2.0f);
    glColor3ub(tR,tG,tB);
    glBegin(GL_TRIANGLES); glVertex2f(23,10); glVertex2f(22,5); glVertex2f(21,5); glEnd();

    glColor3ub(18, 38, 28);  circleW(30,37,4.5f);
    glColor3ub(198,218,240); circleW(29.5f,39.0f,2.0f);
    glColor3ub(tR,tG,tB);
    glBegin(GL_TRIANGLES); glVertex2f(30,37); glVertex2f(29,30); glVertex2f(31,30); glEnd();

    /* Triangle Trees
       L1:(12,32,18)  L2:(18,45,25)  L3:(22,55,32)
       SnowTip:(198,218,240)                          */

    /* TT-01 */
    glColor3ub(tR,tG,tB);
    glBegin(GL_QUADS);
    glVertex2f(4.8f,9);glVertex2f(6.8f,9);glVertex2f(6.8f,15);glVertex2f(4.8f,15);glEnd();
    glColor3ub(12,32,18);
    glBegin(GL_TRIANGLES);glVertex2f(5,25);glVertex2f(-4,15);glVertex2f(14,15);glEnd();
    glColor3ub(18,45,25);
    glBegin(GL_TRIANGLES);glVertex2f(5,30);glVertex2f(-2,20);glVertex2f(12,20);glEnd();
    glColor3ub(22,55,32);
    glBegin(GL_TRIANGLES);glVertex2f(5,35);glVertex2f(0,25);glVertex2f(10,25);glEnd();
    glColor3ub(22,55,32);
    glBegin(GL_TRIANGLES);glVertex2f(5,40);glVertex2f(1.5f,30);glVertex2f(8.5f,30);glEnd();
    glColor3ub(198,218,240);
    glBegin(GL_TRIANGLES);glVertex2f(5,40.8f);glVertex2f(2.5f,36);glVertex2f(7.5f,36);glEnd();
    glColor3ub(198,218,240);
    glBegin(GL_TRIANGLES);glVertex2f(5,35.8f);glVertex2f(0.8f,31);glVertex2f(9.2f,31);glEnd();

    /* TT-02 */
    glColor3ub(tR,tG,tB);
    glBegin(GL_QUADS);
    glVertex2f(14.6f,23);glVertex2f(15.4f,23);glVertex2f(15.4f,25);glVertex2f(14.6f,25);glEnd();
    glColor3ub(12,32,18);
    glBegin(GL_TRIANGLES);glVertex2f(15,31);glVertex2f(10,25);glVertex2f(20,25);glEnd();
    glColor3ub(18,45,25);
    glBegin(GL_TRIANGLES);glVertex2f(15,34);glVertex2f(11,28);glVertex2f(19,28);glEnd();
    glColor3ub(22,55,32);
    glBegin(GL_TRIANGLES);glVertex2f(15,37);glVertex2f(12,31);glVertex2f(18,31);glEnd();
    glColor3ub(22,55,32);
    glBegin(GL_TRIANGLES);glVertex2f(15,40);glVertex2f(13,34);glVertex2f(17,34);glEnd();
    glColor3ub(198,218,240);
    glBegin(GL_TRIANGLES);glVertex2f(15,40.8f);glVertex2f(13.2f,36);glVertex2f(16.8f,36);glEnd();
    glColor3ub(198,218,240);
    glBegin(GL_TRIANGLES);glVertex2f(15,37.5f);glVertex2f(12.5f,33);glVertex2f(17.5f,33);glEnd();

    /* TT-03 */
    glColor3ub(tR,tG,tB);
    glBegin(GL_QUADS);
    glVertex2f(22,19);glVertex2f(23.5f,19);glVertex2f(23.5f,24);glVertex2f(22,24);glEnd();
    glColor3ub(12,32,18);
    glBegin(GL_TRIANGLES);glVertex2f(22.75f,30);glVertex2f(17,22);glVertex2f(28.5f,22);glEnd();
    glColor3ub(18,45,25);
    glBegin(GL_TRIANGLES);glVertex2f(22.75f,33);glVertex2f(18,25);glVertex2f(27.5f,25);glEnd();
    glColor3ub(22,55,32);
    glBegin(GL_TRIANGLES);glVertex2f(22.75f,36);glVertex2f(19,28);glVertex2f(26.5f,28);glEnd();
    glColor3ub(22,55,32);
    glBegin(GL_TRIANGLES);glVertex2f(22.75f,39);glVertex2f(20,31);glVertex2f(25.5f,31);glEnd();
    glColor3ub(198,218,240);
    glBegin(GL_TRIANGLES);glVertex2f(22.75f,39.8f);glVertex2f(20.5f,35);glVertex2f(25.0f,35);glEnd();

    /* TT-04 */
    glColor3ub(tR,tG,tB);
    glBegin(GL_QUADS);
    glVertex2f(42,29);glVertex2f(43.5f,29);glVertex2f(43.5f,34);glVertex2f(42,34);glEnd();
    glColor3ub(12,32,18);
    glBegin(GL_TRIANGLES);glVertex2f(42.75f,40);glVertex2f(37,32);glVertex2f(48.5f,32);glEnd();
    glColor3ub(18,45,25);
    glBegin(GL_TRIANGLES);glVertex2f(42.75f,43);glVertex2f(38,35);glVertex2f(47.5f,35);glEnd();
    glColor3ub(22,55,32);
    glBegin(GL_TRIANGLES);glVertex2f(42.75f,46);glVertex2f(39,38);glVertex2f(46.5f,38);glEnd();
    glColor3ub(22,55,32);
    glBegin(GL_TRIANGLES);glVertex2f(42.75f,49);glVertex2f(40,41);glVertex2f(45.5f,41);glEnd();
    glColor3ub(198,218,240);
    glBegin(GL_TRIANGLES);glVertex2f(42.75f,49.8f);glVertex2f(40.5f,45);glVertex2f(45.0f,45);glEnd();

    /* TT-05 */
    glColor3ub(tR,tG,tB);
    glBegin(GL_QUADS);
    glVertex2f(79.25f,21);glVertex2f(80.75f,21);glVertex2f(80.75f,26);glVertex2f(79.25f,26);glEnd();
    glColor3ub(12,32,18);
    glBegin(GL_TRIANGLES);glVertex2f(80,32);glVertex2f(74.25f,24);glVertex2f(85.75f,24);glEnd();
    glColor3ub(18,45,25);
    glBegin(GL_TRIANGLES);glVertex2f(80,35);glVertex2f(75.25f,27);glVertex2f(84.75f,27);glEnd();
    glColor3ub(22,55,32);
    glBegin(GL_TRIANGLES);glVertex2f(80,38);glVertex2f(76.25f,30);glVertex2f(83.75f,30);glEnd();
    glColor3ub(22,55,32);
    glBegin(GL_TRIANGLES);glVertex2f(80,41);glVertex2f(77.25f,33);glVertex2f(82.75f,33);glEnd();
    glColor3ub(198,218,240);
    glBegin(GL_TRIANGLES);glVertex2f(80,41.8f);glVertex2f(77.8f,37);glVertex2f(82.2f,37);glEnd();

    /* TT-06 */
    glColor3ub(tR,tG,tB);
    glBegin(GL_QUADS);
    glVertex2f(49.25f,25);glVertex2f(50.75f,25);glVertex2f(50.75f,30);glVertex2f(49.25f,30);glEnd();
    glColor3ub(12,32,18);
    glBegin(GL_TRIANGLES);glVertex2f(50,36);glVertex2f(44.25f,28);glVertex2f(55.75f,28);glEnd();
    glColor3ub(18,45,25);
    glBegin(GL_TRIANGLES);glVertex2f(50,39);glVertex2f(45.25f,31);glVertex2f(54.75f,31);glEnd();
    glColor3ub(22,55,32);
    glBegin(GL_TRIANGLES);glVertex2f(50,42);glVertex2f(46.25f,34);glVertex2f(53.75f,34);glEnd();
    glColor3ub(22,55,32);
    glBegin(GL_TRIANGLES);glVertex2f(50,45);glVertex2f(47.25f,37);glVertex2f(52.75f,37);glEnd();
    glColor3ub(198,218,240);
    glBegin(GL_TRIANGLES);glVertex2f(50,45.8f);glVertex2f(47.8f,41);glVertex2f(52.2f,41);glEnd();

    /* TT-07 */
    glColor3ub(tR,tG,tB);
    glBegin(GL_QUADS);
    glVertex2f(94.8f,-5);glVertex2f(96.8f,-5);glVertex2f(96.8f,1);glVertex2f(94.8f,1);glEnd();
    glColor3ub(12,32,18);
    glBegin(GL_TRIANGLES);glVertex2f(95,11);glVertex2f(86,1);glVertex2f(104,1);glEnd();
    glColor3ub(18,45,25);
    glBegin(GL_TRIANGLES);glVertex2f(95,16);glVertex2f(88,6);glVertex2f(102,6);glEnd();
    glColor3ub(22,55,32);
    glBegin(GL_TRIANGLES);glVertex2f(95,21);glVertex2f(90,11);glVertex2f(100,11);glEnd();
    glColor3ub(22,55,32);
    glBegin(GL_TRIANGLES);glVertex2f(95,26);glVertex2f(91.5f,16);glVertex2f(98.5f,16);glEnd();
    glColor3ub(198,218,240);
    glBegin(GL_TRIANGLES);glVertex2f(95,26.8f);glVertex2f(92.2f,22);glVertex2f(97.8f,22);glEnd();
}

/* ================================================================
   Bushes — near-black winter bases, moonlit snow caps
   ================================================================ */
static void drawWinterBushes()
{
    glColor3ub(15, 28, 18);  circleW(10, 2, 8);
    glColor3ub(10, 20, 12);  circleW(0,  1, 5);
    glColor3ub(18, 32, 22);  circleW(19, 0, 4);

    glColor3ub(15, 28, 18);  circleW(70, 2, 8);
    glColor3ub(10, 20, 12);  circleW(60, 1, 5);
    glColor3ub(18, 32, 22);  circleW(79, 0, 4);
    glColor3ub(10, 20, 12);  circleW(87, 0, 6);
    glColor3ub(18, 32, 22);  circleW(98, 0, 7);

    /* Moonlit snow caps */
    glColor3ub(205, 222, 242);
    ellipseW(10.0f,  5.8f,  5.5f, 1.8f);
    ellipseW(0.0f,   4.2f,  3.5f, 1.3f);
    ellipseW(19.0f,  3.0f,  2.8f, 1.0f);
    ellipseW(70.0f,  5.8f,  5.5f, 1.8f);
    ellipseW(60.0f,  4.2f,  3.5f, 1.3f);
    ellipseW(79.0f,  3.0f,  2.8f, 1.0f);
    ellipseW(87.0f,  4.5f,  4.0f, 1.5f);
    ellipseW(98.0f,  5.5f,  5.0f, 1.8f);
}

/* ================================================================
   Ground — deep blue-grey snow with moonlight highlights,
            frozen lake puddles, icy blue shadow bands
   ================================================================ */
static void drawWinterGround()
{
    /* Ground-01 — upper deep shadow snow */
    glColor3ub(88, 108, 138);
    glBegin(GL_POLYGON);
    glVertex2f(-2,28);glVertex2f(20,28);
    glVertex2f(100,30);glVertex2f(100,40);glVertex2f(-2,40);
    glEnd();

    /* Ground-02 — mid moonlit snow */
    glColor3ub(118, 142, 172);
    glBegin(GL_POLYGON);
    glVertex2f(-2,15);glVertex2f(24,15);
    glVertex2f(100,15);glVertex2f(100,30);
    glVertex2f(20,28);glVertex2f(-2,28);
    glEnd();

    /* Ground-03 — bright front snow reflecting moonlight */
    glColor3ub(148, 172, 205);
    glBegin(GL_QUADS);
    glVertex2f(-2,12);glVertex2f(100,12);
    glVertex2f(100,-2);glVertex2f(-2,-2);
    glEnd();

    /* Snow drift mounds — moonlit highlights */
    glColor3ub(178, 198, 228);
    ellipseW(12.0f, 12.2f, 8.0f, 1.5f);
    ellipseW(40.0f, 12.2f, 7.0f, 1.2f);
    ellipseW(68.0f, 12.2f, 9.0f, 1.6f);
    ellipseW(90.0f, 12.2f, 6.5f, 1.2f);

    /* Frozen lake / ice patch — GL_POLYGON reflective blue */
    glColor3ub(62, 88, 135);
    ellipseW(35.0f, 6.5f, 12.0f, 2.8f);

    /* Ice patch moonlight sheen */
    glColor3ub(98, 135, 185);
    ellipseW(33.0f, 7.0f, 5.0f, 1.0f);

    /* Ice edge crack lines — GL_LINES */
    glColor3ub(42, 65, 108);
    glLineWidth(0.8f);
    glBegin(GL_LINES);
    glVertex2f(24.0f, 6.5f); glVertex2f(28.0f, 8.5f);
    glVertex2f(28.0f, 8.5f); glVertex2f(32.0f, 5.5f);
    glVertex2f(38.0f, 9.0f); glVertex2f(44.0f, 6.0f);
    glVertex2f(44.0f, 6.0f); glVertex2f(46.0f, 8.0f);
    glEnd();
    glLineWidth(1.0f);

    /* Shadow lines under snow drifts */
    glColor3ub(58, 78, 112);
    glLineWidth(1.0f);
    glBegin(GL_LINES);
    glVertex2f(4.0f,  12.0f); glVertex2f(20.0f, 12.0f);
    glVertex2f(33.0f, 12.0f); glVertex2f(47.0f, 12.0f);
    glVertex2f(59.0f, 12.0f); glVertex2f(77.0f, 12.0f);
    glVertex2f(83.5f, 12.0f); glVertex2f(96.5f, 12.0f);
    glEnd();
}

/* ================================================================
   Road — dark icy asphalt, moonlit sheen, frost cracks, tyre tracks
   ================================================================ */
static void drawWinterRoad()
{
    /* Dark icy asphalt — blue-black */
    glColor3ub(28, 35, 48);
    glBegin(GL_QUADS);
    glVertex2f(-2,12);glVertex2f(100,12);
    glVertex2f(100,15);glVertex2f(-2,15);
    glEnd();

    /* Moonlit ice reflection sheen */
    glColor3ub(55, 72, 105);
    glBegin(GL_QUADS);
    glVertex2f(-2, 13.0f); glVertex2f(100, 13.0f);
    glVertex2f(100, 13.7f); glVertex2f(-2, 13.7f);
    glEnd();

    /* Tyre track grooves */
    glColor3ub(18, 24, 35);
    glLineWidth(1.0f);
    glBegin(GL_LINES);
    glVertex2f(-2, 12.5f); glVertex2f(100, 12.5f);
    glVertex2f(-2, 14.5f); glVertex2f(100, 14.5f);
    glEnd();

    /* Frost crack lines */
    glColor3ub(78, 102, 148);
    glBegin(GL_LINES);
    glVertex2f(15,12); glVertex2f(18,15);
    glVertex2f(35,12); glVertex2f(33,15);
    glVertex2f(55,13); glVertex2f(58,15);
    glVertex2f(72,12); glVertex2f(70,14);
    glVertex2f(88,12); glVertex2f(91,15);
    glEnd();
}

/* ================================================================
   Houses — dark cold stone walls, snow on roofs,
            warm amber glowing windows, chimney smoke
   ================================================================ */
static void drawWinterHouses()
{
    /* ===== House-01 ===== */

    /* Dark cold blue-stone walls */
    glColor3ub(72, 78, 95);
    glBegin(GL_POLYGON);
    glVertex2f(31,26);glVertex2f(31,31);glVertex2f(35,34);
    glVertex2f(39,31);glVertex2f(39,26);
    glEnd();

    /* Deep shadow side */
    glColor3ub(52, 58, 72);
    glBegin(GL_QUADS);
    glVertex2f(31,26);glVertex2f(29,28);glVertex2f(29,31);glVertex2f(31,31);
    glEnd();

    /* Warm amber window glow halo */
    glColor3ub(188, 128, 42);
    glBegin(GL_QUADS);
    glVertex2f(31.4f,27.0f);glVertex2f(34.6f,27.0f);
    glVertex2f(34.6f,30.0f);glVertex2f(31.4f,30.0f);
    glEnd();
    glColor3ub(255, 235, 168);
    glBegin(GL_QUADS);
    glVertex2f(31.7f,27.3f);glVertex2f(34.3f,27.3f);
    glVertex2f(34.3f,29.7f);glVertex2f(31.7f,29.7f);
    glEnd();
    /* Window glass */
    glColor3ub(255, 198, 88);
    glBegin(GL_QUADS);
    glVertex2f(32,27.5f);glVertex2f(34,27.5f);glVertex2f(34,29.5f);glVertex2f(32,29.5f);
    glEnd();

    /* Second window glow */
    glColor3ub(188, 128, 42);
    glBegin(GL_QUADS);
    glVertex2f(35.4f,27.0f);glVertex2f(38.6f,27.0f);
    glVertex2f(38.6f,30.0f);glVertex2f(35.4f,30.0f);
    glEnd();
    glColor3ub(255, 235, 168);
    glBegin(GL_QUADS);
    glVertex2f(35.7f,27.3f);glVertex2f(38.3f,27.3f);
    glVertex2f(38.3f,29.7f);glVertex2f(35.7f,29.7f);
    glEnd();
    glColor3ub(255, 198, 88);
    glBegin(GL_QUADS);
    glVertex2f(36,27.5f);glVertex2f(38,27.5f);glVertex2f(38,29.5f);glVertex2f(36,29.5f);
    glEnd();

    /* Window frames — GL_LINE_LOOP */
    glColor3ub(38, 28, 18);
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

    /* Very dark roof */
    glColor3ub(28, 18, 12);
    glBegin(GL_QUADS);
    glVertex2f(28,31);glVertex2f(31,34);glVertex2f(35,34);glVertex2f(31,31);
    glEnd();
    glLineWidth(3.0f);
    glBegin(GL_LINES);
    glVertex2f(35,34);glVertex2f(39,31);
    glVertex2f(31,34);glVertex2f(35,34);
    glEnd();
    glLineWidth(1.0f);

    /* Snow on roof — moonlit blue-white */
    glColor3ub(188, 208, 235);
    glBegin(GL_QUADS);
    glVertex2f(28,31);glVertex2f(31,34);glVertex2f(35,34);glVertex2f(31,31);
    glEnd();

    /* Chimney — dark brick */
    glColor3ub(58, 38, 25);
    glBegin(GL_QUADS);
    glVertex2f(31.5f,32.5f);glVertex2f(32.8f,32.5f);
    glVertex2f(32.8f,35.5f);glVertex2f(31.5f,35.5f);
    glEnd();

    /* Animated chimney smoke */
    for(int i = 0; i < SMOKE_COUNT; i++)
    {
        int grey = 88 + i * 10;
        glColor3ub((unsigned char)grey,
                   (unsigned char)grey,
                   (unsigned char)(grey + 15));
        glLineWidth(1.2f);
        glBegin(GL_LINE_LOOP);
        for(int k = 0; k < 32; k++)
        {
            float ang = 2.0f * PI * (float)k / 32.0f;
            glVertex2f(32.15f + w_smokeX[i] + w_smokeR[i] * cosf(ang),
                       w_smokeY[i]           + w_smokeR[i] * sinf(ang) * 0.55f);
        }
        glEnd();
    }
    glLineWidth(1.0f);

    /* ===== House-02 ===== */

    /* Dark slate-blue gabled front */
    glColor3ub(58, 65, 82);
    glBegin(GL_POLYGON);
    glVertex2f(54,26);glVertex2f(62,26);glVertex2f(62,33);
    glVertex2f(58,37);glVertex2f(54,33);
    glEnd();

    /* Shadow edge line */
    glLineWidth(5.0f);
    glColor3ub(28, 32, 45);
    glBegin(GL_LINES);
    glVertex2f(58, 37);glVertex2f(54, 33);
    glEnd();
    glLineWidth(1.0f);

    /* Darker grey-blue extension wing */
    glColor3ub(48, 58, 72);
    glBegin(GL_QUADS);
    glVertex2f(62,26);glVertex2f(73,26);glVertex2f(73,33);glVertex2f(62,33);
    glEnd();

    /* Wing window glow halos */
    glColor3ub(188, 128, 42);
    glBegin(GL_QUADS);
    glVertex2f(63.4f,27.4f);glVertex2f(67.2f,27.4f);glVertex2f(67.2f,31.6f);glVertex2f(63.4f,31.6f);
    glVertex2f(68.2f,27.4f);glVertex2f(71.5f,27.4f);glVertex2f(71.5f,31.6f);glVertex2f(68.2f,31.6f);
    glEnd();
    glColor3ub(255, 198, 88);
    glBegin(GL_QUADS);
    glVertex2f(64,28);glVertex2f(66.5f,28);glVertex2f(66.5f,31);glVertex2f(64,31);
    glVertex2f(68.5f,28);glVertex2f(71,28);glVertex2f(71,31);glVertex2f(68.5f,31);
    glEnd();

    glColor3ub(38,28,18);
    glBegin(GL_LINE_LOOP);
    glVertex2f(64,28);glVertex2f(66.5f,28);glVertex2f(66.5f,31);glVertex2f(64,31);glEnd();
    glBegin(GL_LINE_LOOP);
    glVertex2f(68.5f,28);glVertex2f(71,28);glVertex2f(71,31);glVertex2f(68.5f,31);glEnd();
    glBegin(GL_LINES);
    glVertex2f(65.25f,28);glVertex2f(65.25f,31);
    glVertex2f(64,29.5f); glVertex2f(66.5f,29.5f);
    glVertex2f(69.75f,28);glVertex2f(69.75f,31);
    glVertex2f(68.5f,29.5f);glVertex2f(71,29.5f);
    glEnd();

    /* Very dark connecting roof */
    glColor3ub(22, 15, 10);
    glBegin(GL_QUADS);
    glVertex2f(62,33);glVertex2f(74,33);glVertex2f(71,37);glVertex2f(58,37);
    glEnd();

    /* Snow on connecting roof */
    glColor3ub(188, 208, 235);
    glBegin(GL_QUADS);
    glVertex2f(57.8f,37.2f);glVertex2f(71.2f,37.2f);
    glVertex2f(74.2f,33.2f);glVertex2f(61.8f,33.2f);
    glEnd();

    /* Deep purple tower */
    glColor3ub(55, 38, 72);
    glBegin(GL_POLYGON);
    glVertex2f(65,36);glVertex2f(67,35);glVertex2f(69,36);
    glVertex2f(69,42);glVertex2f(65,42);
    glEnd();

    /* Tower cone */
    glColor3ub(38, 22, 12);
    glBegin(GL_TRIANGLES);
    glVertex2f(64,42);glVertex2f(70,42);glVertex2f(67,46);
    glEnd();

    /* Snow tip on tower */
    glColor3ub(188, 208, 235);
    glBegin(GL_TRIANGLES);
    glVertex2f(65.8f,44.5f);glVertex2f(68.2f,44.5f);glVertex2f(67,46.2f);
    glEnd();

    /* Dark door */
    glColor3ub(28, 18, 10);
    glBegin(GL_QUADS);
    glVertex2f(57,26.1f);glVertex2f(59,26.1f);glVertex2f(59,31);glVertex2f(57,31);
    glEnd();

    /* ===== House-03 ===== */

    /* Dark cold stone walls */
    glColor3ub(62, 68, 85);
    glBegin(GL_QUADS);
    glVertex2f(50,20);glVertex2f(50,26);glVertex2f(60,26);glVertex2f(60,20);
    glEnd();

    /* Very dark roof */
    glColor3ub(35, 22, 15);
    glBegin(GL_QUADS);
    glVertex2f(49,26);glVertex2f(60,26);glVertex2f(65,30);glVertex2f(52,30);
    glEnd();

    /* Slightly lighter side section */
    glColor3ub(72, 78, 98);
    glBegin(GL_POLYGON);
    glVertex2f(60,26);glVertex2f(65,30);glVertex2f(70,26);
    glVertex2f(70,21);glVertex2f(60,20);
    glEnd();

    /* Roof ridge line */
    glLineWidth(5.0f);
    glColor3ub(35, 22, 15);
    glBegin(GL_LINES);
    glVertex2f(64.9f,29.9f);glVertex2f(69.9f,25.9f);
    glEnd();

    /* Snow on roof */
    glColor3ub(188, 208, 235);
    glBegin(GL_POLYGON);
    glVertex2f(48.8f,26.2f);glVertex2f(52.0f,30.3f);
    glVertex2f(65.2f,30.3f);glVertex2f(60.2f,26.2f);
    glEnd();

    /* Dark door */
    glColor3ub(28, 18, 10);
    glBegin(GL_QUADS);
    glVertex2f(53,20);glVertex2f(56,20);glVertex2f(56,25);glVertex2f(53,25);
    glEnd();

    /* Warm amber glowing window */
    glColor3ub(188, 128, 42);
    glBegin(GL_QUADS);
    glVertex2f(62.3f,21.3f);glVertex2f(67.7f,21.3f);
    glVertex2f(67.7f,26.7f);glVertex2f(62.3f,26.7f);
    glEnd();
    glColor3ub(255, 235, 168);
    glBegin(GL_QUADS);
    glVertex2f(62.6f,21.6f);glVertex2f(67.4f,21.6f);
    glVertex2f(67.4f,26.4f);glVertex2f(62.6f,26.4f);
    glEnd();
    glColor3ub(255, 198, 88);
    glBegin(GL_QUADS);
    glVertex2f(63,22);glVertex2f(67,22);glVertex2f(67,26);glVertex2f(63,26);
    glEnd();

    glLineWidth(1.0f);
    glColor3ub(38,28,18);
    glBegin(GL_LINE_LOOP);
    glVertex2f(63,22);glVertex2f(67,22);glVertex2f(67,26);glVertex2f(63,26);
    glEnd();
    glBegin(GL_LINES);
    glVertex2f(65,22);glVertex2f(65,26);
    glVertex2f(63,24);glVertex2f(67,24);
    glEnd();
}

/* ================================================================
   Snow particles — moonlit white-blue tiny circles
   ================================================================ */
static void drawSnow()
{
    for(int i = 0; i < SNOW_COUNT; i++)
    {
        int c = 188 + (i % 6) * 8;
        if(c > 255) c = 255;
        glColor3ub((unsigned char)c,
                   (unsigned char)(c + 10),
                   255);
        circleW(w_snowX[i], w_snowY[i], w_snowR[i]);
    }
}

/* ================================================================
   Large spinning snowflakes — bright icy blue-white
   2D Rotation + 2D Animation
   ================================================================ */
static void drawSpinningFlakes()
{
    for(int i = 0; i < FLAKE_COUNT; i++)
    {
        glPushMatrix();
            glTranslatef(w_flakeX[i], w_flakeY[i], 0.0f);
            glRotatef(w_flakeAngle[i], 0.0f, 0.0f, 1.0f);
            glColor3ub(188, 215, 248);
            drawFlakeShape(1.8f + (float)(i % 3) * 0.5f);
        glPopMatrix();
    }
}

/* ================================================================
   Master draw call
   ================================================================ */
void drawWinterScene()
{
    if(!w_snowInit) initWinter();

    drawWinterSky();
    drawWinterMoon();
    drawWinterHills();
    drawWinterGround();
    drawWinterRoad();
    drawWinterTrees();
    drawWinterHouses();
    drawWinterBushes();
    drawSnow();
    drawSpinningFlakes();
}
