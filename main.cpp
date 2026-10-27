#include <GLFW/glfw3.h>
#include <GL/glut.h> // no meu caso usei sudo dnf install freeglut-devel pra instalar essa lib, vcs eu não sei
#include <iostream>
#include "cores.h" 
#include "primitivas.h"
#include "Camera.h"

static float angulo = 0.0;
bool modoMalha = true;

void redimensiona(int l, int a) {

    glViewport(0, 0, l, a);

    float aspect =  (float)l/(float)a;

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, aspect, 0.1, 500);

    glMatrixMode(GL_MODELVIEW);
}  

Camera camera(vec3(-10, 0, 0)); // posicao da camera

void desenha() {

    glLoadIdentity();

    camera.ativar(); // ativando camera
    
    // esfera 1
    glPushMatrix();
        glTranslatef(0.0, 0.0, -50.0);
        glRotatef(angulo, 1.0, 1.0, 0.0);
        desenhaEsfera(azul, 10.0, 20, 20.0, modoMalha);
    glPopMatrix();


    // esfera 2
    glPushMatrix();
        glTranslatef(20.0, 15.0, -50.0);
        glRotatef(angulo, 1.0, 1.0, 0.0);
        desenhaEsfera(amarelo, 2.5, 5.0, 10.0, modoMalha);
    glPopMatrix();

    angulo += 1.0; // velocidade de rotacao 
}

/* o openGl segue a regra da mão direita, entao o eixo z está saindo da tela */

int main () {

    const int LARGURA = 800;
    const int ALTURA = 600;

    if(!glfwInit())
        return -1;

    GLFWwindow* window =  glfwCreateWindow(LARGURA, ALTURA, "Esferas", NULL, NULL);

    if(!window) {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);


    glClearColor(0.0, 0.0, 0.0, 0.0);
    glEnable(GL_DEPTH_TEST);
    bool teclaAntes = false;
    
    while(!glfwWindowShouldClose(window)) {

        glfwPollEvents();

        bool teclaAtual = glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS;

        if(!teclaAntes && teclaAtual) {
            modoMalha = !modoMalha;
            
        }

        teclaAntes = teclaAtual;

        int largura, altura;
        glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
        glfwGetFramebufferSize(window, &largura, &altura);
        
        redimensiona(largura, altura);
        desenha();

        // cor
        glColor3f(1.0, 0.0, 0.0);

        
        glfwSwapBuffers(window);
    }

    glfwTerminate();
    return 0;
}