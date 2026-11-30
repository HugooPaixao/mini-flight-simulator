#define STB_IMAGE_IMPLEMENTATION
#include <GLFW/glfw3.h>
#include <GL/glut.h> // no meu caso usei sudo dnf install freeglut-devel pra instalar essa lib, vcs eu não sei
#include <iostream>
#include <math.h>
#include "cores.h"
#include "primitivas.h"
#include "Camera.h"
#include "aviao.h"
#include "relevo.h"

const float RAIO_PLANETA = 10.0f;
const float RAIO_SOL = 2.5f;
const float POS_SOL_X = 20.0f;
const float POS_SOL_Y = 15.0f;
const float POS_SOL_Z = -50.0f;

const float ALTURA_VOO = 1.5f;
const float VELOCIDADE_INICIAL = 2.0f;
const float ESCALA_RELEVO=0.7f;

bool modoMalha = false;

// malhas das esferas
Malha malhaPlaneta;
Malha malhaSol;

GLuint texPlaneta;
GLuint textSol;
bool comTextura = true;

void redimensiona(int l, int a) {
    if(a <= 0)
        return;

    glViewport(0, 0, l, a);

    float aspect = (float)l/(float)a;

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    float distanciaSol = sqrtf(POS_SOL_X*POS_SOL_X + POS_SOL_Y*POS_SOL_Y + POS_SOL_Z*POS_SOL_Z);

    float planoProximo = 0.005f*RAIO_PLANETA;
    if(planoProximo < 0.01f)
        planoProximo = 0.01f;

    float planoDistante = 4.0f*RAIO_PLANETA + 2.0f*(distanciaSol + RAIO_SOL);
    if(planoDistante < 500.0f)
        planoDistante = 500.0f;

    gluPerspective(45.0, aspect, planoProximo, planoDistante);

    glMatrixMode(GL_MODELVIEW);
}

void configuraLuz() {
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glEnable(GL_NORMALIZE);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);

    GLfloat luzAmbiente[] = {0.2f, 0.2f, 0.2f, 1.0f};
    GLfloat luzDifusa[] = {1.0f, 1.0f, 1.0f, 1.0f};
    GLfloat luzEspecular[] = {1.0f, 1.0f, 1.0f, 1.0f};
    GLfloat posLuz[] = {POS_SOL_X, POS_SOL_Y, POS_SOL_Z, 1.0f};

    glLightfv(GL_LIGHT0, GL_AMBIENT, luzAmbiente);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, luzDifusa);
    glLightfv(GL_LIGHT0, GL_SPECULAR, luzEspecular);
    glLightfv(GL_LIGHT0, GL_POSITION, posLuz);

    glEnable(GL_LIGHTING);
}

void desenhaPlaneta() {
    // material do planeta que precisa de 4 valores, no caso nosso RGBA mas o azul so tem 3 ai completamos com 1.0
    GLfloat matAmbFDiff[] = {branco[0], branco[1], branco[2], 1.0f};
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, matAmbFDiff);

    if(comTextura) {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texPlaneta);
    }

    glPushMatrix();
        desenhaMalha(malhaPlaneta, branco, modoMalha);
    glPopMatrix();

    glDisable(GL_TEXTURE_2D);
    // desabilita shading
    glDisable(GL_LIGHTING);
}


void desenha(Camera& camera) {
    glLoadIdentity();

    camera.ativar(); // ativando camera

    // o sol está fixo no mundo, não na tela
    configuraLuz();

    // Planeta, agora com shading
    desenhaPlaneta();

     if(comTextura) {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, textSol);
    }

    // Sol, sem o shading, ele é a fonte de luz
    glPushMatrix();
        glTranslatef(POS_SOL_X, POS_SOL_Y, POS_SOL_Z);
        desenhaMalha(malhaSol, amarelo, modoMalha);
    glPopMatrix();

    glDisable(GL_TEXTURE_2D);
}


// cria uma textura 2d a partir de uma imagem RGBA
GLuint criarTextura(int largura, int altura, const GLubyte* pixels) {
    GLuint nome;
    glGenTextures(1, &nome);
    glBindTexture(GL_TEXTURE_2D, nome);

    // em S que é nossa longitude a textura dá a volta no planeta e em T que é nossa latitude trava nos polos
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, largura, altura, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels);

    return nome;
}

GLuint carregarTexturaArquivo(const char* caminho) {
    int largura, altura, canais;
    unsigned char* pixels = stbi_load(caminho, &largura, &altura, &canais, 4);

    if(!pixels) {
        std::cerr << "Erro ao carregar textura: " << caminho << std::endl;
        return 0;
    }

    GLuint id = criarTextura(largura, altura, pixels);
    stbi_image_free(pixels);
    return id;
}

int main() {
    const int LARGURA = 800;
    const int ALTURA = 600;

    if(!glfwInit())
        return -1;

    GLFWwindow* window = glfwCreateWindow(LARGURA, ALTURA, "Mini Simulador de Voo", NULL, NULL);

    if(!window) {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    glClearColor(0.0, 0.0, 0.0, 0.0);
    glEnable(GL_DEPTH_TEST);

    
    stbi_set_flip_vertically_on_load(true);
    glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

    texPlaneta = carregarTexturaArquivo("texturas/planeta.png");
    textSol = carregarTexturaArquivo("texturas/sol.png");
    carregarRelevo("texturas/heightmap.png", ESCALA_RELEVO);

    malhaPlaneta = criaEsfera(RAIO_PLANETA, 120, 120,true);
    malhaSol = criaEsfera(RAIO_SOL, 10, 20,false);

    Aviao aviao(RAIO_PLANETA, ALTURA_VOO, VELOCIDADE_INICIAL);

    // Comeca no ponto mais iluminado do planeta
    vec3 direcaoSol = normalize(vec3(POS_SOL_X, POS_SOL_Y, POS_SOL_Z));
    vec3 direcaoInicial = direcaoSol;
    vec3 frenteInicial = cross(direcaoInicial, vec3(0.0f, 1.0f, 0.0f));

    if(length(frenteInicial) < 1e-4f)
        frenteInicial = cross(direcaoInicial, vec3(1.0f, 0.0f, 0.0f));

    aviao.definirInicio(direcaoInicial, frenteInicial);

    Camera camera(aviao.posicao(), aviao.olhar(), aviao.up());

    bool rAntes = false;
    bool tAntes = false;
    bool espacoAntes = false;
    bool lAntes = false;
    double tempoAnterior = glfwGetTime();

    while(!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        double tempoAtual = glfwGetTime();
        float dt = (float)(tempoAtual - tempoAnterior);
        tempoAnterior = tempoAtual;

        if(dt > 0.1f)
            dt = 0.1f;

        bool rAtual = glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS;
        if(rAtual && !rAntes)
            modoMalha = !modoMalha;
        rAntes = rAtual;

        bool tAtual = glfwGetKey(window, GLFW_KEY_T) == GLFW_PRESS;
        if(tAtual && !tAntes)
            comTextura = !comTextura;
        tAntes = tAtual;

        bool espacoAtual = glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS;
        if(espacoAtual && !espacoAntes)
            aviao.decolar();
        espacoAntes = espacoAtual;

        bool lAtual = glfwGetKey(window, GLFW_KEY_L) == GLFW_PRESS;
        if(lAtual && !lAntes)
            aviao.aterrissar();
        lAntes = lAtual;

        bool acelerar = glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS;
        bool frear = glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS;
        bool esquerda = glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS;
        bool direita = glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS;

        aviao.atualizar(dt, acelerar, frear, esquerda, direita);

        camera.configurar(aviao.posicao(), aviao.olhar(), aviao.up());

        int largura, altura;
        glfwGetFramebufferSize(window, &largura, &altura);

        glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
        redimensiona(largura, altura);
        desenha(camera);

        glfwSwapBuffers(window);
    }

    glfwTerminate();
    return 0;
}
