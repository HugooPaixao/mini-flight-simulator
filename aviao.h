#pragma once

#include "coordenadas.h"

enum EstadoVoo {
    NO_CHAO,
    DECOLANDO,
    VOANDO,
    ATERRISSANDO
};

class Aviao {
private:
    vec3 direcao;
    vec3 frente;

    float altura;
    float velocidade;
    EstadoVoo estado;

    float raioPlaneta;
    float alturaVoo;
    float velocidadeInicial;
    float velocidadeAterrissagem;

    float alturaOlhos;
    float inclinacaoCamera;

    float aceleracao;
    float velocidadeMaxima;
    float taxaSubida;
    float taxaDescida;
    float taxaGiro;

    void moverEmGrandeCirculo(float dt);

public:
    Aviao(float raioPlaneta, float alturaVoo, float velocidadeInicial);

    void definirInicio(const vec3& direcaoInicial, const vec3& frenteInicial);
    void atualizar(float dt, bool acelerar, bool frear, bool esquerda, bool direita);
    void decolar();
    void aterrissar();

    vec3 posicao() const;
    vec3 olhar() const;
    vec3 up() const;

    EstadoVoo getEstado() const { return estado; }
    float getVelocidade() const { return velocidade; }
    float getAltura() const { return altura; }
};
