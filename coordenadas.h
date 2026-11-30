#pragma once

#include <math.h>

struct vec3 {
    float x, y, z;

    vec3(): x(0.0), y(0.0), z(0.0) {};

    vec3(float x_, float y_, float z_): x(x_), y(y_), z(z_) {};

    vec3 operator+(const vec3& v) const {
        return vec3(x+v.x, y+v.y, z+v.z);
    }

    vec3 operator-(const vec3& v) const {
        return vec3(x-v.x, y-v.y, z-v.z);
    }

    vec3 operator-() const {
        return vec3(-x, -y, -z);
    }

    vec3 operator*(float escalar) const {
        return vec3(x*escalar, y*escalar, z*escalar);
    }

    vec3 operator/(float escalar) const {
        return vec3(x/escalar, y/escalar, z/escalar);
    }

    vec3& operator+=(const vec3& v) {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }

    vec3& operator-=(const vec3& v) {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return *this;
    }

    vec3& operator*=(float escalar) {
        x *= escalar;
        y *= escalar;
        z *= escalar;
        return *this;
    }
};

inline float dot(const vec3& a, const vec3& b) {
    return a.x*b.x + a.y*b.y + a.z*b.z;
}

inline vec3 cross(const vec3& a, const vec3& b) {
    return vec3(a.y*b.z - a.z*b.y,
                a.z*b.x - a.x*b.z,
                a.x*b.y - a.y*b.x);
}

inline float length(const vec3& v) {
    return sqrtf(dot(v, v));
}

inline vec3 normalize(const vec3& v) {
    float comprimento = length(v);

    if(comprimento < 1e-6f)
        return vec3(0.0f, 0.0f, 0.0f);

    return v / comprimento;
}

inline vec3 rotacionaEixo(const vec3& v, const vec3& eixo, float angulo) {
    vec3 k = normalize(eixo);
    float c = cosf(angulo);
    float s = sinf(angulo);

    return v*c + cross(k, v)*s + k*dot(k, v)*(1.0f - c);
}


inline float clampf(float valor, float minimo, float maximo){

    if (valor<minimo)
        return minimo;
    if (valor>maximo)
        return maximo;
    return valor;
}


inline void direcaoParaUV(const vec3& direcao, float& u, float& v) {
    vec3 d = normalize(direcao);
    float theta = atan2f(d.x, d.z);
    if(theta < 0.0f)
        theta += 2.0f * M_PI;

    float phi = asinf(clampf(d.y, -1.0f, 1.0f));

    u = theta / (2.0f * M_PI);
    v = (phi + M_PI * 0.5f) / M_PI;
}