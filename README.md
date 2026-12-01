### Compilar e executar no linux:

```bash
g++ main.cpp camera.cpp aviao.cpp -o simulador -lglfw -lGL -lGLU -lglut && ./simulador
```

### Compilar e executar no windows:

```bash
g++ main.cpp camera.cpp aviao.cpp -o simulador -lglfw3 -lopengl32 -lglu32 -lfreeglut && .\main.exe
```

### Controles

| Tecla | Acao |
| --- | --- |
| Espaco | Decolar |
| L | Aterrissar |
| Seta para cima | Aumentar a velocidade |
| Seta para baixo | Diminuir a velocidade |
| Seta para a esquerda | Girar para a esquerda |
| Seta para a direita | Girar para a direita |
| R | Alternar entre modo malha e modo solido |
| T | Ativar ou desativar as texturas |
