#include <fstream>
#include <iostream>
#include <math.h>
#include <vector>
#include <stdlib.h>
#include <time.h>
#include "CSceneManager.h"

// Inclusões do OpenGL Legacy nativo do Windows
#include <windows.h>
#include <GL/gl.h>
#include <GL/glu.h>

#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "glu32.lib")

#define PI 3.14159265358979323846f

// Timing
float deltaTime = 0.0f;
float lastFrame = 0.0f;

// ===== VARIÁVEIS DA CÂMARA LIVRE (FPS) =====
float camX = 0.0f, camY = 5.0f, camZ = 18.0f;
float yaw = -90.0f;
float pitch = 0.0f;
float lastMouseX = 400.0f, lastMouseY = 300.0f;
bool firstMouse = true;

// ===== SISTEMA DE NEVE =====
struct FlocoNeve {
    float x, y, z;
    float velocidade;
};
std::vector<FlocoNeve> flocos;
const int NUM_FLOCOS = 800;

GLUquadricObj* quadric = NULL;

void IniciaQuadric() {
    if (quadric == NULL) {
        quadric = gluNewQuadric();
        gluQuadricDrawStyle(quadric, GLU_FILL);
        gluQuadricNormals(quadric, GLU_SMOOTH);
    }
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

void PrintOpenGLInfo() {}

// ===== FUNÇÕES DO EXERCÍCIO 1 =====

void IniciaNeve() {
    srand((unsigned int)time(NULL));
    for (int i = 0; i < NUM_FLOCOS; i++) {
        FlocoNeve f;
        // Chão ajustado para 15 (espalhado de -15 a 15)
        f.x = (rand() % 3000) / 100.0f - 15.0f;
        f.z = (rand() % 3000) / 100.0f - 15.0f;
        f.y = (rand() % 2000) / 100.0f;
        f.velocidade = 3.0f + (rand() % 200) / 100.0f;
        flocos.push_back(f);
    }
}

void DesenhaNeve(float dt) {
    glDisable(GL_LIGHTING);
    glColor3f(1.0f, 1.0f, 1.0f);

    glBegin(GL_QUADS);
    for (int i = 0; i < NUM_FLOCOS; i++) {
        flocos[i].y -= flocos[i].velocidade * dt;

        if (flocos[i].y < 0.0f) {
            flocos[i].y = 20.0f;
            // Limites ajustados para o chão 15
            flocos[i].x = (rand() % 3000) / 100.0f - 15.0f;
            flocos[i].z = (rand() % 3000) / 100.0f - 15.0f;
        }

        float s = 0.05f;
        float px = flocos[i].x;
        float py = flocos[i].y;
        float pz = flocos[i].z;

        glVertex3f(px - s, py - s, pz);
        glVertex3f(px + s, py - s, pz);
        glVertex3f(px + s, py + s, pz);
        glVertex3f(px - s, py + s, pz);

        glVertex3f(px, py - s, pz - s);
        glVertex3f(px, py - s, pz + s);
        glVertex3f(px, py + s, pz + s);
        glVertex3f(px, py + s, pz - s);
    }
    glEnd();

    glEnable(GL_LIGHTING);
}

void DesenhaChao() {
    glColor3f(0.95f, 0.95f, 1.0f);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    // Tamanho do chão reduzido para 15
    glVertex3f(-15.0f, 0.0f, 15.0f);
    glVertex3f(15.0f, 0.0f, 15.0f);
    glVertex3f(15.0f, 0.0f, -15.0f);
    glVertex3f(-15.0f, 0.0f, -15.0f);
    glEnd();
}

void DesenhaArvore(float posX, float posY, float posZ, float scaleX, float scaleY, float scaleZ) {
    IniciaQuadric();
    glPushMatrix();
    glTranslatef(posX, posY, posZ);
    glScalef(scaleX, scaleY, scaleZ);

    glColor3f(0.5f, 0.25f, 0.0f);
    glPushMatrix();
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quadric, 0.4f, 0.4f, 2.0f, 20, 20);
    glPopMatrix();

    glColor3f(0.0f, 0.7f, 0.0f);
    glPushMatrix();
    glTranslatef(0.0f, 1.0f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quadric, 1.5f, 0.0f, 2.5f, 20, 20);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 2.2f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quadric, 1.2f, 0.0f, 2.0f, 20, 20);
    glPopMatrix();

    glPopMatrix();
}

void DesenhaBonecoNeve(float anguloBalanco) {
    IniciaQuadric();
    glPushMatrix();

    glRotatef(anguloBalanco, 0.0f, 0.0f, 1.0f);

    glColor3f(1.0f, 1.0f, 1.0f);
    glPushMatrix();
    glTranslatef(0.0f, 1.0f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 2.4f, 0.0f);
    gluSphere(quadric, 0.7f, 30, 30);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 3.5f, 0.0f);
    gluSphere(quadric, 0.5f, 30, 30);
    glPopMatrix();

    // Olhos (Pretos)
    glColor3f(0.0f, 0.0f, 0.0f);
    glPushMatrix();
    glTranslatef(-0.2f, 3.6f, 0.45f);
    gluSphere(quadric, 0.08f, 15, 15);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.2f, 3.6f, 0.45f);
    gluSphere(quadric, 0.08f, 15, 15);
    glPopMatrix();

    // Nariz (Cenoura - Laranja)
    glColor3f(1.0f, 0.5f, 0.0f);
    glPushMatrix();
    glTranslatef(0.0f, 3.45f, 0.47f);
    gluCylinder(quadric, 0.06f, 0.0f, 0.4f, 15, 15);
    glPopMatrix();

    // Chapéu (Azul)
    glColor3f(0.2f, 0.2f, 0.8f);
    glPushMatrix();
    glTranslatef(0.0f, 3.85f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quadric, 0.6f, 0.6f, 0.1f, 20, 20);
    glTranslatef(0.0f, 0.0f, 0.1f);
    gluCylinder(quadric, 0.4f, 0.4f, 0.8f, 20, 20);
    glTranslatef(0.0f, 0.0f, 0.8f);
    gluDisk(quadric, 0.0f, 0.4f, 20, 1);
    glPopMatrix();

    // Botões (Vermelhos)
    glColor3f(1.0f, 0.1f, 0.1f);
    glPushMatrix();
    glTranslatef(0.0f, 2.6f, 0.68f);
    gluSphere(quadric, 0.08f, 15, 15);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 2.1f, 0.69f);
    gluSphere(quadric, 0.08f, 15, 15);
    glPopMatrix();

    glPopMatrix();
}
// ===============================================

int main()
{
    if (!glfwInit()) return -1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_COMPAT_PROFILE);

    GLFWmonitor* primary = glfwGetPrimaryMonitor();
    const GLFWvidmode* mode = glfwGetVideoMode(primary);
    int monitorX, monitorY;
    glfwGetMonitorPos(primary, &monitorX, &monitorY);

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Exercicio 1 - Cena Completa", NULL, NULL);
    if (window == NULL) { glfwTerminate(); return -1; }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    glfwSetWindowPos(window, monitorX + (mode->width - SCR_WIDTH) / 2, monitorY + (mode->height - SCR_HEIGHT) / 2);
    glfwShowWindow(window);

    InputManager& input = InputManager::GetInstance();
    input.Initialize(window);
    input.SetCursorMode(GLFW_CURSOR_DISABLED);

    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) return -1;

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_MULTISAMPLE);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

    IniciaNeve();

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init();

    CSceneManager* pSceneManager = new CSceneManager();

    // Render loop
    while (!glfwWindowShouldClose(window))
    {
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        float currentFrame = (float)glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        // ===== 1. CÁLCULO DA DIREÇÃO DO RATO (LOOK) =====
        double mouseX, mouseY;
        glfwGetCursorPos(window, &mouseX, &mouseY);

        if (firstMouse) {
            lastMouseX = (float)mouseX;
            lastMouseY = (float)mouseY;
            firstMouse = false;
        }

        float xoffset = (float)mouseX - lastMouseX;
        float yoffset = lastMouseY - (float)mouseY;
        lastMouseX = (float)mouseX;
        lastMouseY = (float)mouseY;

        float sensitivity = 0.1f;
        yaw += xoffset * sensitivity;
        pitch += yoffset * sensitivity;

        if (pitch > 89.0f) pitch = 89.0f;
        if (pitch < -89.0f) pitch = -89.0f;

        float dirX = cos(yaw * PI / 180.0f) * cos(pitch * PI / 180.0f);
        float dirY = sin(pitch * PI / 180.0f);
        float dirZ = sin(yaw * PI / 180.0f) * cos(pitch * PI / 180.0f);

        float rightX = -dirZ;
        float rightZ = dirX;
        float length = sqrt(rightX * rightX + rightZ * rightZ);
        if (length > 0) { rightX /= length; rightZ /= length; }

        // ===== 2. MOVIMENTO DO TECLADO (WASD) =====
        float velocity = 15.0f * deltaTime;

        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
            camX += dirX * velocity;
            camY += dirY * velocity;
            camZ += dirZ * velocity;
        }
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
            camX -= dirX * velocity;
            camY -= dirY * velocity;
            camZ -= dirZ * velocity;
        }
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
            camX -= rightX * velocity;
            camZ -= rightZ * velocity;
        }
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
            camX += rightX * velocity;
            camZ += rightZ * velocity;
        }
        if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) {
            camY += velocity;
        }
        if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
            camY -= velocity;
        }
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
            glfwSetWindowShouldClose(window, true);
        }

        // ===== 3. RENDERIZAÇÃO DA CENA =====
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glUseProgram(0);

        GLfloat lightPos[] = { 10.0f, 20.0f, 15.0f, 1.0f };
        glLightfv(GL_LIGHT0, GL_POSITION, lightPos);

        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        gluPerspective(45.0, (double)SCR_WIDTH / (double)SCR_HEIGHT, 0.1, 100.0);

        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();

        gluLookAt(camX, camY, camZ,
            camX + dirX, camY + dirY, camZ + dirZ,
            0.0, 1.0, 0.0);

        DesenhaChao();

        // Posições das árvores ajustadas para caber no novo chão 15x15
        DesenhaArvore(-8.0f, 0.0f, -5.0f, 1.2f, 1.2f, 1.2f);
        DesenhaArvore(-4.0f, 0.0f, -12.0f, 1.5f, 1.5f, 1.5f);
        DesenhaArvore(8.0f, 0.0f, -7.0f, 1.0f, 1.0f, 1.0f);
        DesenhaArvore(12.0f, 0.0f, -12.0f, 1.6f, 1.6f, 1.6f);
        DesenhaArvore(-12.0f, 0.0f, -13.0f, 1.3f, 1.3f, 1.3f);
        DesenhaArvore(10.0f, 0.0f, 2.0f, 0.9f, 0.9f, 0.9f);

        DesenhaNeve(deltaTime);

        float angulo = sin(glfwGetTime() * 3.0f) * 45.0f;

        glPushMatrix();
        glTranslatef(0.0f, 0.0f, 0.0f);
        DesenhaBonecoNeve(angulo);
        glPopMatrix();

        input.Update();

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    if (pSceneManager) { delete pSceneManager; pSceneManager = NULL; }
    if (quadric) { gluDeleteQuadric(quadric); }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwTerminate();
    return 0;
}