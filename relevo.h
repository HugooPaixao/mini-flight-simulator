#pragma once

#include <vector>
#include <iostream>
#include "coordenadas.h"
#include "stb_image.h"

struct MapaRelevo {
    int largura = 0;
    int altura = 0;
    float escala = 0.0f;
    std::vector<float> dados;
};

inline MapaRelevo& obterMapaRelevo() {
    static MapaRelevo mapa;
    return mapa;
}

inline bool carregarRelevo(const char* caminho, float escalaRelevo) {
    int larg, alt, canais;
    unsigned char* img = stbi_load(caminho, &larg, &alt, &canais, 1);

    if(!img) {
        std::cerr << "Erro ao carregar heightmap: " << caminho << std::endl;
        return false;
    }

    MapaRelevo& mapa = obterMapaRelevo();
    mapa.largura = larg;
    mapa.altura = alt;
    mapa.escala = escalaRelevo;
    mapa.dados.resize(larg * alt);

    for(int i = 0; i < larg * alt; i++)
        mapa.dados[i] = img[i] / 255.0f;

    stbi_image_free(img);
    return true;
}

inline float amostrarRelevoUV(float u, float v) {
    const MapaRelevo& mapa = obterMapaRelevo();
    if(mapa.dados.empty() || mapa.largura <= 0 || mapa.altura <= 0)
        return 0.0f;

    u = u - floorf(u);
    v = clampf(v, 0.0f, 1.0f);

    float fx = u * (mapa.largura - 1);
    float fy = v * (mapa.altura - 1);

    int x0 = (int)fx;
    int y0 = (int)fy;
    int x1 = (x0 + 1) % mapa.largura;
    int y1 = (y0 + 1 < mapa.altura) ? (y0 + 1) : (mapa.altura - 1);

    float tx = fx - x0;
    float ty = fy - y0;

    float h00 = mapa.dados[y0 * mapa.largura + x0];
    float h10 = mapa.dados[y0 * mapa.largura + x1];
    float h01 = mapa.dados[y1 * mapa.largura + x0];
    float h11 = mapa.dados[y1 * mapa.largura + x1];

    float h0 = h00 + (h10 - h00) * tx;
    float h1 = h01 + (h11 - h01) * tx;

    return (h0 + (h1 - h0) * ty) * mapa.escala;
}

inline float relevoEm(const vec3& direcao) {
    float u = 0.0f;
    float v = 0.0f;
    direcaoParaUV(direcao, u, v);
    return amostrarRelevoUV(u, v);
}