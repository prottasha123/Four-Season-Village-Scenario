#include <GL/glut.h>
#include <stdlib.h>
#include "summer.h"
#include "rainy.h"
#include "winter.h"
#include "spring.h"

static int g_season = 0;  // 0=Summer  1=Rainy  2=Winter  3=Spring
static const char* g_names[] = {"SUMMER","RAINY","WINTER","SPRING"};

/* -------- HUD: season label + controls hint -------- */
//static void drawHUD()
//{
//    /* Season name — shadow pass, then white pass */
//    glColor3ub(0, 0, 0);
//    glRasterPos2f(68.4f, 65.3f);
//    for(const char* c = g_names[g_season]; *c; c++)
//        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
//
//    glColor3ub(255, 255, 255);
//    glRasterPos2f(68.0f, 65.7f);
//    for(const char* c = g_names[g_season]; *c; c++)
//        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
//
//    /* Controls hint */
//    glColor3ub(210, 235, 255);
//    glRasterPos2f(2.0f, 67.0f);
//    const char* hint = "[ <- -> ] Arrow Keys  |  [ 1 ] Summer  [ 2 ] Rainy  [ 3 ] Winter  [ 4 ] Spring  |  ESC: Quit";
//    for(const char* c = hint; *c; c++)
//        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);
//}

/* -------- Display -------- */
static void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    switch(g_season)
    {
        case 0: drawSummerScene(); break;
        case 1: drawRainyScene();  break;
        case 2: drawWinterScene(); break;
        case 3: drawSpringScene(); break;
    }
    //drawHUD();
    glutSwapBuffers();
}

/* -------- Keyboard: 1-4 and ESC -------- */
static void keyboard(unsigned char key, int, int)
{
    switch(key)
    {
        case '1': g_season = 0; break;
        case '2': g_season = 1; break;
        case '3': g_season = 2; break;
        case '4': g_season = 3; break;
        case 27:  exit(0);
    }
    glutPostRedisplay();
}

/* -------- Special Keys: LEFT / RIGHT arrows -------- */
static void specialKeys(int key, int, int)
{
    if     (key == GLUT_KEY_RIGHT) g_season = (g_season + 1) % 4;
    else if(key == GLUT_KEY_LEFT)  g_season = (g_season + 3) % 4;
    glutPostRedisplay();
}

/* -------- Animation timer (~60 fps) -------- */
static void timerCB(int)
{
    switch(g_season)
    {
        case 0: updateSummerAnimation(); break;
        case 1: updateRainyAnimation();  break;
        case 2: updateWinterAnimation(); break;
        case 3: updateSpringAnimation(); break;
    }
    glutPostRedisplay();
    glutTimerFunc(16, timerCB, 0);
}

/* -------- Init -------- */
static void init()
{
    glClearColor(0.05f, 0.05f, 0.05f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-2, 100, -2, 70);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(900, 600);
    glutInitWindowPosition(100, 50);
    glutCreateWindow("4 Seasons — Village Scene");
    init();
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutTimerFunc(16, timerCB, 0);
    glutMainLoop();
    return 0;
}
