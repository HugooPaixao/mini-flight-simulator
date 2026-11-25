#include "aviao.h"
#include "relevo.h"
#include <math.h>

static const float PI = 3.14159265358979323846f;

Aviao::Aviao(float raioPlaneta_, float alturaVoo_, float velocidadeInicial_) {
    raioPlaneta = raioPlaneta_;
    alturaVoo = alturaVoo_;
    velocidadeInicial = velocidadeInicial_;
    velocidadeAterrissagem = 0.0f;

    alturaOlhos = 0.02f * raioPlaneta;

    inclinacaoCamera = 30.0f * PI / 180.0f;

    aceleracao = 2.0f;
    velocidadeMaxima = 6.0f;
    taxaSubida = 1.0f;
    taxaDescida = 1.0f;
    taxaGiro = 60.0f * PI / 180.0f;

    direcao = vec3(0, 0, 1);
    frente = vec3(0, 1, 0);
    altura = 0.0f;
    velocidade = 0.0f;
    estado = NO_CHAO;
}

void Aviao::definirInicio(const vec3& direcaoInicial, const vec3& frenteInicial) {
    direcao = normalize(direcaoInicial);

    frente = normalize(frenteInicial - direcao * dot(frenteInicial, direcao));

    if(length(frente) < 1e-4f) {
        frente = normalize(cross(direcao, vec3(0, 1, 0)));

        if(length(frente) < 1e-4f) {
            frente = normalize(cross(direcao, vec3(1, 0, 0)));
        }
    }

    altura = 0.0f;
    velocidade = 0.0f;
    estado = NO_CHAO;
}

void Aviao::decolar() {
    if(estado == NO_CHAO) {
        estado = DECOLANDO;
        velocidade = 0.0f;
    }
}

void Aviao::aterrissar() {
    if(estado == VOANDO) {
        velocidadeAterrissagem = velocidade;
        estado = ATERRISSANDO;
    }
}

vec3 Aviao::posicao() const {
    return direcao * (raioPlaneta + relevoEm(direcao) + altura + alturaOlhos);
}

vec3 Aviao::olhar() const {
    return normalize(frente * cosf(inclinacaoCamera) - direcao * sinf(inclinacaoCamera));
}

vec3 Aviao::up() const {
    return direcao;
}

void Aviao::moverEmGrandeCirculo(float dt) {
    if(velocidade <= 0.0f)
        return;

    vec3 eixo = normalize(cross(direcao, frente));

    if(length(eixo) < 1e-4f)
        return;

    float raioAtual = raioPlaneta + relevoEm(direcao) + altura + alturaOlhos;
    float angulo = velocidade * dt / raioAtual;

    direcao = normalize(rotacionaEixo(direcao, eixo, angulo));
    frente = rotacionaEixo(frente, eixo, angulo);

    frente = normalize(frente - direcao * dot(frente, direcao));
}

void Aviao::atualizar(float dt, bool acelerar, bool frear, bool esquerda, bool direita) {
    if(dt <= 0.0f)
        return;

    if(dt > 0.1f)
        dt = 0.1f;

    switch(estado) {
        case NO_CHAO:
            break;

        case DECOLANDO:
            altura += taxaSubida * dt;

            if(altura >= alturaVoo) {
                altura = alturaVoo;
                velocidade = velocidadeInicial;
                estado = VOANDO;
            }
            break;

        case VOANDO:
            if(acelerar)
                velocidade += aceleracao * dt;

            if(frear)
                velocidade -= aceleracao * dt;

            if(velocidade < 0.0f)
                velocidade = 0.0f;

            if(velocidade > velocidadeMaxima)
                velocidade = velocidadeMaxima;

            if(esquerda)
                frente = rotacionaEixo(frente, direcao, taxaGiro * dt);

            if(direita)
                frente = rotacionaEixo(frente, direcao, -taxaGiro * dt);

            frente = normalize(frente - direcao * dot(frente, direcao));

            moverEmGrandeCirculo(dt);
            break;

        case ATERRISSANDO:
            altura -= taxaDescida * dt;

            if(altura <= 0.0f) {
                altura = 0.0f;
                velocidade = 0.0f;
                estado = NO_CHAO;
            } else {
                if(alturaVoo > 0.0f)
                    velocidade = velocidadeAterrissagem * (altura / alturaVoo);

                moverEmGrandeCirculo(dt);
            }
            break;
    }
}
