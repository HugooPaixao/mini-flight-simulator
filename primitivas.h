#include <vector>
#include <math.h>

struct vec3 {
    float x, y, z;
    vec3(): x(0.0), y(0.0), z(0.0) {};
    vec3(float x_, float y_, float z_): x(x_), y(y_), z(z_) {};
};

void desenhaEsfera(color cor,GLfloat raio, GLuint nStacks, GLuint nSectors, bool modo) {

    std::vector<std::vector<GLuint> > indices; // cada linha eh um vetor
    std::vector<vec3> pontos;    

    const GLfloat PI = 3.14159265;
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


    //renderiza a malha de pontos da esfera ou ela solida
    glColor3fv(cor);
    
    // mudando pra modo preenchido ou com malha
    if(modo)
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    else
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    
    for(GLuint i = 0; i < nStacks; i++) {

        glBegin(GL_TRIANGLE_STRIP);

        for(GLuint j = 0; j < nSectors; j++) {

            GLuint index =  indices[i][j];
            glVertex3fv(&pontos[index].x);

            index =  indices[i+1][j];
            glVertex3fv(&pontos[index].x);

            if(j == nSectors-1) {

                // pega o 0 e liga com o 0 da linha de baixo do ultimo vertice
                index =  indices[i][0]; 
                glVertex3fv(&pontos[index].x);
                index =  indices[i+1][0];
                glVertex3fv(&pontos[index].x);
            }
        }
    }

    glEnd();
}