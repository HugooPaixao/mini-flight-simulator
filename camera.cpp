#include "Camera.h"
#include <GL/glu.h>

Camera::Camera(vec3 position) {
    configurar(position, vec3(0, 0, -1), vec3(0, 1, 0));
}

Camera::Camera(vec3 position, vec3 direction, vec3 up) {
    configurar(position, direction, up);
}

Camera::~Camera() { }

void Camera::configurar(vec3 position, vec3 direction, vec3 up) {
    pos = position;
    dir = normalize(direction);
    acima = normalize(up);
    esq = normalize(cross(acima, dir));
}

void Camera::ativar() {
    vec3 visao = pos + dir;
    gluLookAt(pos.x, pos.y, pos.z, visao.x, visao.y, visao.z, acima.x, acima.y, acima.z);
}
