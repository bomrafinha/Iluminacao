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
- **Botão Direito do Mouse + Movimento**: Rotacionar câmera (olhar ao redor)
- **Scroll do Mouse**: Zoom in/out
- **Space**: Resetar câmera

### Iluminação (NOVO!)
**Posição da Luz:**
- **I/K**: Mover luz para cima/baixo (eixo Y)
- **J/L**: Mover luz para esquerda/direita (eixo X)
- **U/O**: Mover luz para frente/trás (eixo Z)

**Intensidade da Luz:**
- **1/2**: Diminuir/Aumentar luz **Ambiente** (iluminação base)
- **3/4**: Diminuir/Aumentar luz **Difusa** (iluminação principal)
- **5/6**: Diminuir/Aumentar luz **Especular** (reflexos brilhantes)

### Geral
- **ESC**: Sair

### Configurações
Para ajustar a sensibilidade do mouse, edite a variável `mouseSensitivity` no início do arquivo `main.cpp`:
```cpp
float mouseSensitivity = 0.05f;  // Valor padrão, ajuste conforme necessário
```

## Características Implementadas

✅ Iluminação Phong em todos os objetos  
✅ Controles de teclado para mover a fonte de luz  
✅ Controles de intensidade da luz em tempo real  
✅ Vetores normais em todas as geometrias  
✅ Componentes ambient, diffuse e specular  
✅ Compatibilidade com texturas existentes  
✅ Configuração para Linux no Code::Blocks  

## Modelo de Iluminação

O projeto utiliza **Iluminação Phong**, composta por 3 componentes:

### 1. Luz Ambiente (Ambient)
- **O que é**: Iluminação uniforme que atinge todos os objetos igualmente
- **Efeito**: Garante que nenhuma parte da cena fique completamente escura
- **Controle**: Teclas **1** (diminui) e **2** (aumenta)
- **Valor padrão**: 0.2 (20%)
- **Faixa**: 0.0 a 1.0

### 2. Luz Difusa (Diffuse)
- **O que é**: Iluminação principal que depende do ângulo entre a superfície e a luz
- **Efeito**: Cria o efeito de sombreamento nos objetos
- **Controle**: Teclas **3** (diminui) e **4** (aumenta)
- **Valor padrão**: 0.8 (80%)
- **Faixa**: 0.0 a 2.0

### 3. Luz Especular (Specular)
- **O que é**: Reflexos brilhantes que aparecem em superfícies metálicas
- **Efeito**: Cria "highlights" que mudam conforme você move a câmera
- **Controle**: Teclas **5** (diminui) e **6** (aumenta)
- **Valor padrão**: 1.0 (100%)
- **Faixa**: 0.0 a 3.0

**Dica**: Experimente ajustar cada componente separadamente para entender seu efeito visual!  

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
