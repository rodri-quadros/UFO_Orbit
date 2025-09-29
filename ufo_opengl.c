/*
    ALUNOS:
    - Rodrigo Nascimento Vieira Quadros - 1220203289
    - Lucas Carvalho Oliveira - 1220104102
    - Luan Labrujó - 1220107352
    - Mateus Maia Doin - 1220100925
*/

#include <GL/glut.h>
#include <stdio.h>

#if defined(_MSC_VER)
  #define _USE_MATH_DEFINES
#endif
#include <math.h>
#include <stdbool.h>

static float g_rotation_angle = 0.0f;
static float g_speed_global   = 1.0f;
static bool  g_paused         = false;

static float orbitAngle   = 0.0f;
static float orbitSpeed   = 0.8f;
static float orbitRadX    = 0.7f;
static float orbitRadY    = 0.45f;
static float centerX      = 0.0f;
static float centerY      = 0.0f;
static bool  faceTangent  = false;

#ifndef M_PI
  #define M_PI 3.14159265358979323846
#endif

void desenhaEscudoFlamengo() {
    float cor_vermelho[3] = { 0.8f, 0.0f, 0.0f };
    float cor_preto[3]    = { 0.1f, 0.1f, 0.1f };
    float altura_total = 0.4f;
    float largura_max  = 0.35f;
    int   num_listras  = 8;
    float altura_listra = altura_total / num_listras;
    for (int i = 0; i < num_listras; i++) {
        if (i % 2 == 0) glColor3fv(cor_vermelho);
        else            glColor3fv(cor_preto);
        float y_superior = (altura_total / 2.0f) - (i * altura_listra);
        float y_inferior = y_superior - altura_listra;
        float largura_atual = largura_max;
        if (i >= 5) {
            float fator_reducao = (i - 4) * 0.25f;
            largura_atual = largura_max * (1.0f - fator_reducao);
            if (largura_atual < 0.05f) largura_atual = 0.05f;
        }
        if (i == 0) {
            largura_atual = largura_max * 0.9f;
        }
        float x_esquerda = -largura_atual / 2.0f;
        float x_direita  =  largura_atual / 2.0f;
        glBegin(GL_QUADS);
            glVertex2f(x_direita,  y_superior);
            glVertex2f(x_esquerda, y_superior);
            glVertex2f(x_esquerda, y_inferior);
            glVertex2f(x_direita,  y_inferior);
        glEnd();
    }
}

void init() {
    glClearColor(0.1f, 0.1f, 0.2f, 1.0f);
}

void update(int value) {
    if (!g_paused) {
        g_rotation_angle += 60.0f * (1.0f/60.0f) * g_speed_global;
        if (g_rotation_angle >= 360.0f) g_rotation_angle -= 360.0f;
        orbitAngle += orbitSpeed * (1.0f/60.0f) * g_speed_global;
        if (orbitAngle > 2.0f * (float)M_PI) orbitAngle -= 2.0f * (float)M_PI;
    }
    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    float x = centerX + orbitRadX * cosf(orbitAngle);
    float y = centerY + orbitRadY * sinf(orbitAngle);
    glTranslatef(x, y, 0.0f);
    if (faceTangent) {
        float dx = -orbitRadX * sinf(orbitAngle);
        float dy =  orbitRadY * cosf(orbitAngle);
        float angZ = atan2f(dy, dx) * 180.0f / (float)M_PI;
        glRotatef(angZ, 0.0f, 0.0f, 1.0f);
    }
    glRotatef(g_rotation_angle, 0.0f, 0.0f, 1.0f);
    desenhaEscudoFlamengo();
    glutSwapBuffers();
}

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1.0, 1.0, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);
}

void keyboard(unsigned char key, int x, int y) {
    (void)x; (void)y;
    switch (key) {
        case 27:
            glutLeaveMainLoop();
            return;
        case ' ':
            g_paused = !g_paused;
            break;
        case '+': case '=':
            g_speed_global *= 1.15f;
            if (g_speed_global > 5.0f) g_speed_global = 5.0f;
            break;
        case '-': case '_':
            g_speed_global /= 1.15f;
            if (g_speed_global < 0.1f) g_speed_global = 0.1f;
            break;
        case ']':
            orbitRadX *= 1.05f; orbitRadY *= 1.05f;
            if (orbitRadX > 0.95f) orbitRadX = 0.95f;
            if (orbitRadY > 0.95f) orbitRadY = 0.95f;
            break;
        case '[':
            orbitRadX /= 1.05f; orbitRadY /= 1.05f;
            if (orbitRadX < 0.10f) orbitRadX = 0.10f;
            if (orbitRadY < 0.10f) orbitRadY = 0.10f;
            break;
        case 'P': case 'p':
            orbitSpeed *= 1.12f; if (orbitSpeed > 8.0f) orbitSpeed = 8.0f;
            break;
        case 'O': case 'o':
            orbitSpeed /= 1.12f; if (orbitSpeed < 0.05f) orbitSpeed = 0.05f;
            break;
        case 'T': case 't':
            faceTangent = !faceTangent;
            break;
        case 'R': case 'r':
            g_rotation_angle = 0.0f;
            g_speed_global   = 1.0f;
            g_paused         = false;
            orbitAngle  = 0.0f;
            orbitSpeed  = 0.8f;
            orbitRadX   = 0.7f;
            orbitRadY   = 0.45f;
            centerX = centerY = 0.0f;
            faceTangent = false;
            break;
        default:
            break;
    }
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Escudo do Flamengo - Rotacao + Orbita Eliptica (OpenGL)");
    init();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(0, update, 0);
    glutMainLoop();
    return 0;
}
