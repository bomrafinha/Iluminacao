# GLFW Tie Fighter - Trabalho T3 Iluminação

Projeto de Computação Gráfica com iluminação Phong implementada em um cenário 3D de Star Wars.

## 📝 Descrição

Cenário 3D interativo com Tie Fighters, X-Wings, Estrela da Morte e outros objetos, todos iluminados dinamicamente usando o modelo de iluminação Phong. O projeto permite controle total da câmera, posição e intensidade da luz em tempo real.

## 🔧 Compilação

### Linux (Terminal)
```bash
cd GLFW_Tie_Fighter
g++ -o GLFW_Tie_Fighter main.cpp src/*.cpp -Iinclude -lGL -lGLEW -lglfw -lGLU -ldl -lpthread -std=c++14
./GLFW_Tie_Fighter
```

### Code::Blocks (Linux)
1. Abrir `GLFW_Tie_Fighter.cbp`
2. Selecionar target **"Linux Debug"** ou **"Linux Release"**
3. Compilar e executar (F9)

### Code::Blocks (Windows)
1. Abrir `GLFW_Tie_Fighter.cbp`
2. Selecionar target **"Windows Debug"** ou **"Windows Release"**
3. Compilar e executar (F9)

## 🎮 Controles

### Câmera
- **W/S**: Mover para frente/trás
- **A/D**: Mover para esquerda/direita  
- **E/C**: Mover para cima/baixo
- **Botão Direito do Mouse + Movimento**: Rotacionar câmera
- **Scroll do Mouse**: Zoom in/out
- **R**: Resetar câmera (posição, rotação e zoom)

### Iluminação - Posição da Luz
- **I/K**: Mover luz no eixo Y (cima/baixo)
- **J/L**: Mover luz no eixo X (esquerda/direita)
- **U/O**: Mover luz no eixo Z (frente/trás)

### Iluminação - Intensidade
- **1/2**: Diminuir/Aumentar luz **Ambiente**
- **3/4**: Diminuir/Aumentar luz **Difusa**
- **5/6**: Diminuir/Aumentar luz **Especular**
- **T**: Resetar iluminação (intensidades e posição)

### Geral
- **ESC**: Sair do programa

## 💡 Modelo de Iluminação Phong

### Componentes da Iluminação

#### 1. Luz Ambiente (Ambient)
- Iluminação uniforme base da cena
- Garante que nenhuma área fique completamente escura
- Valor padrão: 0.2 (20%)
- Faixa ajustável: 0.0 a 1.0

#### 2. Luz Difusa (Diffuse)
- Iluminação principal baseada no ângulo superfície-luz
- Cria o efeito de sombreamento nos objetos
- Valor padrão: 0.8 (80%)
- Faixa ajustável: 0.0 a 2.0

#### 3. Luz Especular (Specular)
- Reflexos brilhantes em superfícies metálicas
- Cria highlights que mudam com a posição da câmera
- Valor padrão: 1.0 (100%)
- Faixa ajustável: 0.0 a 3.0

**Fórmula Final**: `Cor = Ambiente + Difusa + Especular`

## ✨ Características Implementadas

✅ Iluminação Phong completa em todos os objetos  
✅ Vetores normais em todas as geometrias (Cube, Sphere, Cylinder, Hexagon, TieWing, Plate)  
✅ Controles de posição da luz (6 teclas)  
✅ Controles de intensidade da luz em tempo real (6 teclas)  
✅ Controle de câmera com mouse (botão direito + movimento)  
✅ Zoom com scroll do mouse  
✅ Sensibilidade de mouse ajustável  
✅ Teclas de reset (R para câmera, T para iluminação)  
✅ Compatibilidade com texturas existentes  
✅ Configuração multiplataforma (Linux e Windows)  

## 🎯 Requisitos

- **OpenGL**: 3.3 ou superior
- **GLFW**: 3.x
- **GLEW**: Gerenciador de extensões OpenGL
- **GLM**: Biblioteca de matemática para gráficos
- **Compilador**: C++14 ou superior

## 📁 Estrutura do Projeto

```
GLFW_Tie_Fighter/
├── main.cpp              # Loop principal e controles
├── vertex.glsl           # Vertex shader com normais
├── fragment.glsl         # Fragment shader com Phong
├── include/              # Headers das classes
│   ├── Cube.h, Sphere.h, Cylinder.h
│   ├── Hexagon.h, TieWing.h, Plate.h
│   ├── TieFighter.h, XWing.h
│   └── Shader.h, Camera.h, Texture.h
├── src/                  # Implementações (.cpp)
└── imagens/              # Texturas
```

## ⚙️ Configurações Ajustáveis

### Sensibilidade do Mouse
Edite em `main.cpp` (linha ~51):
```cpp
float mouseSensitivity = 0.05f;  // Ajuste conforme necessário
```

### Valores Padrão de Iluminação
Edite em `main.cpp` (linhas ~45-47):
```cpp
float ambientIntensity = 0.2f;
float diffuseIntensity = 0.8f;
float specularIntensity = 1.0f;
```

## 👨‍💻 Desenvolvimento

Trabalho desenvolvido para a disciplina de **Computação Gráfica (FBI4007)**  
Universidade de Caxias do Sul - 2025/4

### Implementação Baseada em
- Projeto de referência: `GLFW_Iluminacao_1b`
- Modelo de iluminação: Phong Shading
- Padrão seguido: LearnOpenGL tutorials
