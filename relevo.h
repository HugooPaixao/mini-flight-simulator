#pragma once

#include "coordenadas.h"

/* 
deslocamento do solo em relação ao raio do planeta nada direção dada enquando o planeta é uma
esfera lisa, pois com o relevo o solo deixa de tá a raio do centro e passa a tá a raio+relevo
*/

inline float relevoEm(const vec3& direcao) {
    return 0.0f;
}
