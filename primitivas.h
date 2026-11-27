#include <vector>
#include <math.h>
#include "coordenadas.h"

struct Malha {
    std::vector<GLfloat> vertices; // x, y, z de cada vertice;
    std::vector<GLfloat> normais; // nx, ny, nz de cada vertice;
};

// fica numa funcao so porque o relevo vai alterar apenas esta conta
vec3 pontoNaEsfera(GLfloat raio, GLuint i, GLuint j, GLuint nStacks, GLuint nSectors) {
    const GLfloat PI = 3.14159265358979323846;

    GLfloat phi = -PI/2.0 + i * (PI/nStacks);
    GLfloat theta = (j % nSectors) * (2*PI/nSectors); // % faz a ultima coluna fechar na primeira

    return vec3(raio*cos(phi)*sin(theta), raio*sin(phi), raio*cos(phi)*cos(theta));
}

// guarda um vertice (posicao e normal) na malha
void adicionaVertice(Malha& malha, const vec3& p, const vec3& n) {
    malha.vertices.push_back(p.x);
    malha.vertices.push_back(p.y);
    malha.vertices.push_back(p.z);

    malha.normais.push_back(n.x);
    malha.normais.push_back(n.y);
    malha.normais.push_back(n.z);
}

// Cria a malha uma vez antes do loop, em vez de refazer a conta a cada frame
Malha criaEsfera(GLfloat raio, GLuint nStacks, GLuint nSectors) {

    Malha malha;

    for(GLuint i = 0; i < nStacks; i++) {
        for(GLuint j = 0; j < nSectors; j++) {

            // os 4 cantos do quadrado i, j
            vec3 a = pontoNaEsfera(raio, i,   j,   nStacks, nSectors);
            vec3 b = pontoNaEsfera(raio, i+1, j,   nStacks, nSectors);
            vec3 c = pontoNaEsfera(raio, i,   j+1, nStacks, nSectors);
            vec3 d = pontoNaEsfera(raio, i+1, j+1, nStacks, nSectors);

            // numa esfera lisa é a propria posicao dividida pelo raio
            adicionaVertice(malha, a, a / raio);
            adicionaVertice(malha, b, b / raio);
            adicionaVertice(malha, c, c / raio);

            adicionaVertice(malha, c, c / raio);
            adicionaVertice(malha, b, b / raio);
            adicionaVertice(malha, d, d / raio);
        }
    }

    return malha;
}

void desenhaMalha(const Malha& malha, color cor, bool modo) {

    // so vale para o que for desenhado sem shading, com shading vale o material
    glColor3fv(cor);

    // mudando pra modo preenchido ou com malha
    if(modo)
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    else
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    //habilita e vincula buffers de desenho
    glEnableClientState(GL_VERTEX_ARRAY);
    glEnableClientState(GL_NORMAL_ARRAY);

    glVertexPointer(3, GL_FLOAT, 0, malha.vertices.data());
    glNormalPointer(GL_FLOAT, 0, malha.normais.data());

    glDrawArrays(GL_TRIANGLES, 0, (GLsizei)(malha.vertices.size() / 3));

    //desabilita uso de buffers
    glDisableClientState(GL_NORMAL_ARRAY);
    glDisableClientState(GL_VERTEX_ARRAY);
}