#include "coordenadas.h"

class Camera {
private:
    vec3 pos;
    vec3 dir;
    vec3 esq;
    vec3 acima;

public:
    Camera(vec3 pos);
    ~Camera();
    void ativar();
};
