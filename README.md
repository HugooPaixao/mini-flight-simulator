### Compilar e executar no linux:

```bash
g++ main.cpp camera.cpp -o simulador -lglfw -lGL -lGLU -lglut && ./simulador
```
### Compilar e executar no windows:

```bash
 g++ main.cpp camera.cpp -o simulador -lglfw3 -lopengl32 -lglu32 -lfreeglut && .\main.exe
```

### Para alternar entre modos malha e preenchido pressione a tecla R

