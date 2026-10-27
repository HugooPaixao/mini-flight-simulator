#include "Camera.h"
#include <GL/glu.h>

Camera::Camera(vec3 position) {

    pos =  vec3(position);
    dir = vec3(0, 0, -1);
    esq = vec3(-1, 0, 0);
    acima = vec3(0, 1, 0);

}

Camera::~Camera() { }

void Camera::ativar() {
    vec3 visao =  pos+dir;
    gluLookAt(pos.x, pos.y, pos.z, visao.x, visao.y, visao.z, acima.x, acima.y, acima.z);
}