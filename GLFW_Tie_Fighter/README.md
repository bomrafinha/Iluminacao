# GLFW Tie Fighter - Trabalho T3 Iluminação

Projeto de Computação Gráfica com iluminação Phong implementada.

## Descrição

Cenário 3D de Star Wars com Tie Fighters, X-Wings, Estrela da Morte e outros objetos, todos iluminados dinamicamente usando o modelo de iluminação Phong.

## Compilação

### Linux (Terminal)
```bash
g++ -o GLFW_Tie_Fighter main.cpp src/*.cpp -Iinclude -lGL -lGLEW -lglfw -lGLU -ldl -lpthread -std=c++14
./GLFW_Tie_Fighter
```

### Code::Blocks (Linux)
1. Abrir `GLFW_Tie_Fighter.cbp`
2. Selecionar target "Linux Debug" ou "Linux Release"
3. Compilar e executar (F9)

## Controles

### Câmera
- **W/S**: Frente/Trás
- **A/D**: Esquerda/Direita  
- **E/C**: Cima/Baixo
- **Mouse**: Olhar ao redor
- **Space**: Resetar câmera

### Iluminação (NOVO!)
- **I/K**: Mover luz para cima/baixo (eixo Y)
- **J/L**: Mover luz para esquerda/direita (eixo X)
- **U/O**: Mover luz para frente/trás (eixo Z)

### Geral
- **ESC**: Sair

## Características Implementadas

✅ Iluminação Phong em todos os objetos  
✅ Controles de teclado para mover a fonte de luz  
✅ Vetores normais em todas as geometrias  
✅ Componentes ambient, diffuse e specular  
✅ Compatibilidade com texturas existentes  
✅ Configuração para Linux no Code::Blocks  

## Requisitos

- OpenGL 3.3+
- GLFW 3.x
- GLEW
- GLM
- C++14 ou superior

## Estrutura do Projeto

```
GLFW_Tie_Fighter/
├── main.cpp              # Código principal com loop de renderização
├── vertex.glsl           # Vertex shader com suporte a normais
├── fragment.glsl         # Fragment shader com iluminação Phong
├── include/              # Headers das classes
│   ├── Cube.h
│   ├── Sphere.h
│   ├── Cylinder.h
│   ├── Hexagon.h
│   ├── TieWing.h
│   ├── Plate.h
│   ├── TieFighter.h
│   ├── XWing.h
│   └── ...
├── src/                  # Implementações
│   ├── Cube.cpp
│   ├── Sphere.cpp
│   └── ...
└── imagens/              # Texturas
```

## Autor

Trabalho desenvolvido para a disciplina de Computação Gráfica (FBI4007)
