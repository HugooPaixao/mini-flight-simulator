#include <vector>
#include <math.h>
#include "coordenadas.h"

void desenhaEsfera(color cor, GLfloat raio, GLuint nStacks, GLuint nSectors, bool modo) {

    std::vector<std::vector<GLuint> > indices; // cada linha eh um vetor
    std::vector<vec3> pontos;    

    const GLfloat PI = 3.14159265358979323846;
    GLfloat varPhi = PI/nStacks; // nStacks
    GLfloat varTheta =  2*PI/nSectors; // nSectors

    for(GLuint i = 0; i <= nStacks; i++) {

        GLfloat phi = -PI/2.0 + i*varPhi;
        GLfloat temp = raio*cos(phi);
        GLfloat y = raio * sin(phi);

        std:: vector<GLuint> pt;

        for(GLuint j = 0; j < nSectors; j++) {

            GLfloat theta = j*varTheta;
            GLfloat x = temp*sin(theta);
            GLfloat z = temp*cos(theta);

            pontos.push_back(vec3(x, y, z));

            GLuint index = pontos.size()-1;
            pt.push_back(index);
        }
        indices.push_back(pt);
    }


    glColor3fv(cor);
    
    // mudando pra modo preenchido ou com malha
    if(modo)
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    else
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    

      
    // ao ativar o cull face ele deixa a imagem mais limpa
    // se quiserem ver é so descomentar as 3 linhas abaixo e o glDisable(); no fim da função

    /*glEnable(GL_CULL_FACE);
    glFrontFace(GL_CCW);
    glCullFace(GL_BACK); */
    
    //renderiza a malha de pontos da esfera ou ela solida
    for(GLuint i = 0; i < nStacks; i++) {

        glBegin(GL_TRIANGLE_STRIP);

        for(GLuint j = 0; j < nSectors; j++) {

            GLuint index =  indices[i][j];
            glNormal3f(pontos[index].x / raio, pontos[index].y / raio, pontos[index].z / raio);
            glVertex3fv(&pontos[index].x);

            index =  indices[i+1][j];
            glNormal3f(pontos[index].x / raio, pontos[index].y / raio, pontos[index].z / raio);
            glVertex3fv(&pontos[index].x);

            if(j == nSectors-1) {

                // pega o 0 e liga com o 0 da linha de baixo do ultimo vertice
                index =  indices[i][0]; 
                glNormal3f(pontos[index].x / raio, pontos[index].y / raio, pontos[index].z / raio);
                glVertex3fv(&pontos[index].x);

                index =  indices[i+1][0];
                glNormal3f(pontos[index].x / raio, pontos[index].y / raio, pontos[index].z / raio);
                glVertex3fv(&pontos[index].x);
            }
        }
        glEnd();
    }

    //glDisable(GL_CULL_FACE);
}