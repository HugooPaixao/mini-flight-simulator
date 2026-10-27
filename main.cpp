#include <GLFW/glfw3.h>
#include <GL/glut.h> // no meu caso usei sudo dnf install freeglut-devel pra instalar essa lib, vcs eu não sei
#include <iostream>
#include "cores.h" 
#include "primitivas.h"

static float angulo = 0.0;

void redimensiona(int l, int a) {

    //glViewport(0, 0, l/3, a/3);

    float aspect =  (float)l/(float)a;

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, aspect, 0.1, 500);

    glMatrixMode(GL_MODELVIEW);
}  

void desenha() {

    glLoadIdentity();
    
    // esfera 1
    glPushMatrix();
        glTranslatef(-2.0, -3.0, -40.0);
        glRotatef(angulo, 1.0, 1.0, 0.0);
        desenhaEsfera(azul, 10.0, 20, 20.0);
    glPopMatrix();


    // esfera 2
    glPushMatrix();
        glTranslatef(20.0, 15.0, -50.0);
        glRotatef(angulo, 1.0, 1.0, 0.0);
        desenhaEsfera(branco, 2.5, 5.0, 10.0);
    glPopMatrix();

    angulo += 0.8;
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
    
    while(!glfwWindowShouldClose(window)) {

        if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
            
            glfwSetWindowShouldClose(window, GLFW_TRUE);
        }

        glfwPollEvents();

        glClear(GL_COLOR_BUFFER_BIT);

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