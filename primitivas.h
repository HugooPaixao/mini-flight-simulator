#include <vector>
#include <math.h>
#include "coordenadas.h"
#include "relevo.h"

struct Malha {
    std::vector<GLfloat> vertices; // x, y, z de cada vertice;
    std::vector<GLfloat> normais; // nx, ny, nz de cada vertice;
    std::vector<GLfloat> texcoords; // u e v de cada vertice;
};

// fica numa funcao so porque o relevo vai alterar apenas esta conta
inline vec3 pontoNaEsfera(GLfloat raio, GLuint i, GLuint j, GLuint nStacks, GLuint nSectors, bool comRelevo) {
    const GLfloat PI = 3.14159265358979323846;

    GLfloat phi = -PI/2.0 + i * (PI/nStacks);
    GLfloat theta = (j % nSectors) * (2*PI/nSectors); // % faz a ultima coluna fechar na primeira

    vec3 dir(cosf(phi)*sinf(theta), sinf(phi), cosf(phi)*cosf(theta));
    GLfloat r = comRelevo ? (raio + relevoEm(dir)) : raio;
    return dir * r;
}

// guarda um vertice (posicao e normal) na malha
void adicionaVertice(Malha& malha, const vec3& p, const vec3& n, GLfloat u, GLfloat v) {
    malha.vertices.push_back(p.x);
    malha.vertices.push_back(p.y);
    malha.vertices.push_back(p.z);

    malha.normais.push_back(n.x);
    malha.normais.push_back(n.y);
    malha.normais.push_back(n.z);

    malha.texcoords.push_back(u);
    malha.texcoords.push_back(v);
}

// Cria a malha uma vez antes do loop, em vez de refazer a conta a cada frame
inline Malha criaEsfera(GLfloat raio, GLuint nStacks, GLuint nSectors, bool comRelevo) {

    Malha malha;

    std::vector<std::vector<vec3>> posicoes(nStacks + 1, std::vector<vec3>(nSectors + 1));
    std::vector<std::vector<vec3>> normais(nStacks + 1, std::vector<vec3>(nSectors + 1));

    for(GLuint i = 0; i <= nStacks; i++) {
        for(GLuint j = 0; j <= nSectors; j++) {
            posicoes[i][j] = pontoNaEsfera(raio, i, j, nStacks, nSectors, comRelevo);
        }
    }

    for(GLuint i = 0; i <= nStacks; i++) {
        for(GLuint j = 0; j <= nSectors; j++) {
            vec3 dir = normalize(posicoes[i][j]);

            if(!comRelevo || i == 0 || i == nStacks) {
                normais[i][j] = dir;
            } else {
                GLuint jAnt = (j + nSectors - 1) % nSectors;
                GLuint jProx = (j + 1) % nSectors;

                vec3 tangenteTheta = posicoes[i][jProx] - posicoes[i][jAnt];
                vec3 tangentePhi = posicoes[i + 1][j] - posicoes[i - 1][j];

                vec3 n = normalize(cross(tangenteTheta, tangentePhi));
                normais[i][j] = (length(n) > 1e-5f) ? n : dir;
            }
        }
    }

    for(GLuint i = 0; i < nStacks; i++) {
        for(GLuint j = 0; j < nSectors; j++) {
            GLfloat u0 = (GLfloat)j / nSectors;
            GLfloat u1 = (GLfloat)(j + 1) / nSectors;
            GLfloat v0 = (GLfloat)i / nStacks;
            GLfloat v1 = (GLfloat)(i + 1) / nStacks;

            adicionaVertice(malha, posicoes[i][j],         normais[i][j],         u0, v0);
            adicionaVertice(malha, posicoes[i][j + 1],     normais[i][j + 1],     u1, v0);
            adicionaVertice(malha, posicoes[i + 1][j],     normais[i + 1][j],     u0, v1);

            adicionaVertice(malha, posicoes[i][j + 1],     normais[i][j + 1],     u1, v0);
            adicionaVertice(malha, posicoes[i + 1][j + 1], normais[i + 1][j + 1], u1, v1);
            adicionaVertice(malha, posicoes[i + 1][j],     normais[i + 1][j],     u0, v1);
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
    glEnableClientState(GL_TEXTURE_COORD_ARRAY);

    glVertexPointer(3, GL_FLOAT, 0, malha.vertices.data());
    glNormalPointer(GL_FLOAT, 0, malha.normais.data());
    glTexCoordPointer(2, GL_FLOAT, 0, malha.texcoords.data());

    glDrawArrays(GL_TRIANGLES, 0, (GLsizei)(malha.vertices.size() / 3));

    //desabilita uso de buffers
    glDisableClientState(GL_TEXTURE_COORD_ARRAY);
    glDisableClientState(GL_NORMAL_ARRAY);
    glDisableClientState(GL_VERTEX_ARRAY);
}