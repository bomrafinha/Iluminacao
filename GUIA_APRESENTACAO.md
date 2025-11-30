# 🎓 Guia de Apresentação - Trabalho T3 Iluminação

**IMPORTANTE**: Este documento é apenas para estudo. Não leve para a apresentação!

---

## 📋 Visão Geral do Trabalho

### O que foi pedido?
Implementar iluminação no projeto `GLFW_TieFighter` seguindo o exemplo do `GLFW_Iluminacao_1b`.

### O que você fez?
1. ✅ Adicionou vetores normais em TODAS as geometrias
2. ✅ Modificou os shaders para suportar iluminação Phong
3. ✅ Implementou controles de teclado para mover a luz
4. ✅ **EXTRA**: Adicionou controles de intensidade da luz
5. ✅ **EXTRA**: Melhorou controles de câmera (mouse, zoom)

---

## 🎯 Parte 1: Conceitos Fundamentais

### O que é Iluminação Phong?

**Resposta para o professor:**
"O modelo de iluminação Phong divide a luz em três componentes que, somadas, criam uma iluminação realista. É um modelo clássico e eficiente, ideal para aplicações em tempo real como esta."

**Os 3 componentes:**

#### 1. **Luz Ambiente (Ambient)**
- **O que é**: Luz uniforme que ilumina tudo igualmente
- **Por que existe**: Simula luz que rebate de todas as direções no ambiente
- **Efeito prático**: Garante que nada fique 100% preto
- **Fórmula**: `ambient = light.ambient * texColor`

**Onde está no código**: `fragment.glsl` linha 33
```glsl
vec3 ambient = light.ambient * texColor;
```

#### 2. **Luz Difusa (Diffuse)**
- **O que é**: Iluminação principal baseada no ângulo superfície-luz
- **Por que existe**: Cria o efeito de sombreamento nos objetos
- **Efeito prático**: Quanto mais perpendicular a luz atinge, mais brilhante fica
- **Fórmula**: `diffuse = light.diffuse * max(dot(normal, lightDir), 0.0) * texColor`

**Onde está no código**: `fragment.glsl` linhas 36-39
```glsl
vec3 norm = normalize(Normal);
vec3 lightDir = normalize(light.position - FragPos);
float diff = max(dot(norm, lightDir), 0.0);
vec3 diffuse = light.diffuse * diff * texColor;
```

**Conceito importante**: O `dot product` (produto escalar) calcula o cosseno do ângulo entre a normal e a direção da luz. Quanto mais alinhados, maior o valor (mais luz).

#### 3. **Luz Especular (Specular)**
- **O que é**: Reflexos brilhantes em superfícies metálicas
- **Por que existe**: Simula highlights que você vê em objetos brilhantes
- **Efeito prático**: Muda conforme você move a câmera
- **Fórmula**: `specular = light.specular * pow(max(dot(viewDir, reflectDir), 0.0), shininess) * material.specular`

**Onde está no código**: `fragment.glsl` linhas 42-45
```glsl
vec3 viewDir = normalize(viewPos - FragPos);
vec3 reflectDir = reflect(-lightDir, norm);
float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
vec3 specular = light.specular * (spec * material.specular);
```

**Conceito importante**: A função `reflect()` calcula a direção de reflexão perfeita. O `pow()` com `shininess` controla o tamanho do highlight (valores altos = highlight pequeno e focado).

---

## 🔧 Parte 2: Implementação Técnica

### 2.1 Adição de Normais nas Geometrias

**O que são normais?**
Vetores perpendiculares à superfície que indicam "para onde a superfície está olhando".

**Por que são necessárias?**
Para calcular como a luz interage com a superfície (ângulo de incidência).

**Formato dos vértices:**
- **Antes**: `[x, y, z, u, v]` = 5 floats
- **Depois**: `[x, y, z, nx, ny, nz, u, v]` = 8 floats

**Exemplo no Cubo** (`src/Cube.cpp` linhas 11-43):
```cpp
float vertices[] = {
    // positions          // normals           // tex coords
    // back face (normal aponta para -Z)
   -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 1.0f,
    0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 1.0f,
    // ... (cada face tem sua normal)
};
```

**Exemplo na Esfera** (`src/Sphere.cpp` linhas 31-39):
```cpp
// Normal é a direção radial normalizada
float nx = x / radius;
float ny = y / radius;
float nz = z / radius;

vertices.insert(vertices.end(), {x, y, z, nx, ny, nz, u, v});
```

**Conceito importante**: Para uma esfera, a normal em qualquer ponto é simplesmente o vetor da posição normalizado (aponta radialmente para fora).

**Atualização dos Vertex Attributes** (`src/Cube.cpp` linhas 66-71):
```cpp
// position attribute (location 0)
glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
// normal attribute (location 1)
glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
// texture coords attribute (location 2)
glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
```

**Conceito importante**: O stride mudou de `5 * sizeof(float)` para `8 * sizeof(float)` porque agora cada vértice tem 8 valores.

---

### 2.2 Modificação dos Shaders

#### Vertex Shader (`vertex.glsl`)

**O que mudou:**
1. Adicionou input de normais (location 1)
2. Moveu tex coords para location 2
3. Adicionou outputs para o fragment shader

**Código completo** (`vertex.glsl` linhas 1-21):
```glsl
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoord;

out vec3 FragPos;
out vec3 Normal;
out vec2 TexCoord;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    FragPos = vec3(model * vec4(aPos, 1.0));
    Normal = mat3(transpose(inverse(model))) * aNormal;
    TexCoord = aTexCoord;
    
    gl_Position = projection * view * vec4(FragPos, 1.0);
}
```

**Conceito CRÍTICO** (linha 17):
```glsl
Normal = mat3(transpose(inverse(model))) * aNormal;
```

**Por que não é simplesmente `model * aNormal`?**
Porque transformações não-uniformes (como escala diferente em X, Y, Z) distorcem as normais. A matriz `transpose(inverse(model))` corrige isso, garantindo que as normais permaneçam perpendiculares à superfície.

**Exemplo para o professor:**
"Se eu escalar um cubo apenas no eixo X, as normais das faces laterais ficariam inclinadas se eu usasse apenas a matriz model. A matriz normal (transpose-inverse) corrige essa distorção."

#### Fragment Shader (`fragment.glsl`)

**Estruturas de dados** (linhas 4-16):
```glsl
struct Material {
    sampler2D diffuse;
    vec3 specular;
    float shininess;
};

struct Light {
    vec3 position;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};
```

**Cálculo completo da iluminação** (linhas 30-48):
```glsl
void main()
{
    // Mix das texturas
    vec3 texColor = mix(texture(texture1, TexCoord), texture(texture2, TexCoord), 0.5).rgb;
    
    // Ambient
    vec3 ambient = light.ambient * texColor;
    
    // Diffuse
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(light.position - FragPos);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = light.diffuse * diff * texColor;
    
    // Specular
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    vec3 specular = light.specular * (spec * material.specular);
    
    vec3 result = ambient + diffuse + specular;
    FragColor = vec4(result, 1.0);
}
```

---

### 2.3 Controles de Iluminação

#### Variáveis Globais (`main.cpp` linhas 42-48):
```cpp
// lighting
glm::vec3 lightPos(5.0f, 5.0f, 5.0f);

// Intensidades ajustáveis
float ambientIntensity = 0.2f;
float diffuseIntensity = 0.8f;
float specularIntensity = 1.0f;
```

#### Controles de Posição (`main.cpp` linhas 241-252):
```cpp
// Controles da luz (posição)
if (glfwGetKey(app.getWindow(), GLFW_KEY_I) == GLFW_PRESS)
    lightPos.y += lightSpeed;  // Sobe
if (glfwGetKey(app.getWindow(), GLFW_KEY_K) == GLFW_PRESS)
    lightPos.y -= lightSpeed;  // Desce
if (glfwGetKey(app.getWindow(), GLFW_KEY_J) == GLFW_PRESS)
    lightPos.x -= lightSpeed;  // Esquerda
if (glfwGetKey(app.getWindow(), GLFW_KEY_L) == GLFW_PRESS)
    lightPos.x += lightSpeed;  // Direita
if (glfwGetKey(app.getWindow(), GLFW_KEY_U) == GLFW_PRESS)
    lightPos.z += lightSpeed;  // Frente
if (glfwGetKey(app.getWindow(), GLFW_KEY_O) == GLFW_PRESS)
    lightPos.z -= lightSpeed;  // Trás
```

#### Controles de Intensidade (`main.cpp` linhas 255-285):
```cpp
// Luz Ambiente (1 = diminui, 2 = aumenta)
if (glfwGetKey(app.getWindow(), GLFW_KEY_1) == GLFW_PRESS) {
    ambientIntensity -= 0.01f;
    if (ambientIntensity < 0.0f) ambientIntensity = 0.0f;
}
// ... (similar para difusa e especular)
```

#### Passagem para o Shader (`main.cpp` linhas 311-317):
```cpp
// Configura iluminação
shader.setVec3("light.position", lightPos);
shader.setVec3("viewPos", cameraPos);

// Propriedades da luz (usando intensidades ajustáveis)
shader.setVec3("light.ambient", ambientIntensity, ambientIntensity, ambientIntensity);
shader.setVec3("light.diffuse", diffuseIntensity, diffuseIntensity, diffuseIntensity);
shader.setVec3("light.specular", specularIntensity, specularIntensity, specularIntensity);

// Propriedades do material
shader.setVec3("material.specular", 0.5f, 0.5f, 0.5f);
shader.setFloat("material.shininess", 32.0f);
```

---

### 2.4 Melhorias de Câmera (EXTRAS)

#### Controle com Botão Direito do Mouse

**Variável de controle** (`main.cpp` linha 40):
```cpp
bool rightMousePressed = false;
```

**Callback do botão** (`main.cpp` linhas 88-98):
```cpp
void mouse_button_callback(GLFWwindow* window, int button, int action, int mods) {
    if (button == GLFW_MOUSE_BUTTON_RIGHT) {
        if (action == GLFW_PRESS) {
            rightMousePressed = true;
            firstMouse = true;
        } else if (action == GLFW_RELEASE) {
            rightMousePressed = false;
        }
    }
}
```

**Modificação no mouse_callback** (`main.cpp` linhas 62-69):
```cpp
void mouse_callback(GLFWwindow* window, double xpos, double ypos) {
    // Só move a câmera se o botão direito estiver pressionado
    if (!rightMousePressed) {
        lastX = xpos;
        lastY = ypos;
        return;
    }
    // ... resto do código
}
```

**Por que isso é melhor?**
Em conexões remotas, o cursor "preso" pode causar problemas. Com o botão direito, você tem controle total.

#### Zoom com Scroll

**Callback do scroll** (`main.cpp` linhas 100-107):
```cpp
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset) {
    // Zoom in/out com o scroll do mouse
    fov -= (float)yoffset * 2.0f;
    if (fov < 1.0f)  fov = 1.0f;
    if (fov > 90.0f) fov = 90.0f;
}
```

**Uso na projeção** (`main.cpp` linha 293):
```cpp
glm::mat4 projection = glm::perspective(glm::radians(fov), ...);
```

**Conceito**: FOV menor = zoom in (campo de visão estreito). FOV maior = zoom out (campo de visão amplo).

#### Sensibilidade Ajustável

**Variável global** (`main.cpp` linha 51):
```cpp
float mouseSensitivity = 0.05f;
```

**Uso** (`main.cpp` linhas 77-78):
```cpp
xoffset *= mouseSensitivity;
yoffset *= mouseSensitivity;
```

---

### 2.5 Funções de Reset

#### Reset da Câmera (`main.cpp` linhas 54-61):
```cpp
void resetCam() {
    cameraPos   = glm::vec3(0.0f, 0.0f,  10.0f);
    cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
    cameraUp    = glm::vec3(0.0f, 1.0f,  0.0f);
    yaw   = -90.0f;
    pitch = 0.0f;
    fov   = 45.0f;
}
```

**Chamada**: Tecla **R** (`main.cpp` linha 239)

#### Reset da Iluminação (`main.cpp` linhas 63-68):
```cpp
void resetLighting() {
    ambientIntensity = 0.2f;
    diffuseIntensity = 0.8f;
    specularIntensity = 1.0f;
    lightPos = glm::vec3(5.0f, 5.0f, 5.0f);
}
```

**Chamada**: Tecla **T** (`main.cpp` linha 288)

---

## 🎤 Parte 3: Roteiro de Apresentação

### 1. Introdução (30 segundos)
"Implementei iluminação Phong no projeto Tie Fighter. O modelo Phong divide a luz em três componentes: ambiente, difusa e especular, que somadas criam uma iluminação realista."

### 2. Demonstração Visual (1 minuto)
**Execute o programa e mostre:**
1. Cena inicial iluminada
2. Pressione **1** várias vezes → "Aqui diminuo a luz ambiente, veja como fica mais escuro"
3. Pressione **2** várias vezes → "Agora aumento de volta"
4. Pressione **I/K/J/L** → "Posso mover a luz e ver o sombreamento mudar"
5. Pressione **5** → "Aqui diminuo os reflexos especulares"
6. Pressione **6** várias vezes → "E aqui aumento, veja os highlights metálicos"
7. Use mouse + botão direito → "Implementei controle de câmera com mouse"
8. Use scroll → "E zoom com scroll"

### 3. Explicação Técnica (2 minutos)

**Parte A - Normais:**
"Primeiro, adicionei vetores normais em todas as geometrias. As normais são vetores perpendiculares à superfície que indicam para onde ela está 'olhando'. Por exemplo, no cubo, cada face tem uma normal apontando para fora. Na esfera, a normal é o vetor de posição normalizado, apontando radialmente."

**Mostre o código**: `src/Cube.cpp` linha 14 ou `src/Sphere.cpp` linha 34

**Parte B - Shaders:**
"Modifiquei os shaders para processar essas normais. No vertex shader, transformo as normais usando transpose-inverse da matriz model, porque transformações não-uniformes podem distorcê-las."

**Mostre o código**: `vertex.glsl` linha 17

"No fragment shader, implementei o modelo Phong. Calculo a luz ambiente multiplicando a intensidade pela cor da textura. A luz difusa usa o produto escalar entre a normal e a direção da luz - quanto mais alinhados, mais luz. E a luz especular usa a direção de reflexão e a posição da câmera para criar os highlights."

**Mostre o código**: `fragment.glsl` linhas 33-48

**Parte C - Controles:**
"Implementei controles de teclado para mover a luz nos três eixos (I/K, J/L, U/O) e ajustar as intensidades (teclas 1-6). Os valores são passados como uniforms para o shader a cada frame."

**Mostre o código**: `main.cpp` linhas 311-317

### 4. Extras Implementados (30 segundos)
"Além do solicitado, implementei controle de câmera com botão direito do mouse, zoom com scroll, sensibilidade ajustável e teclas de reset (R para câmera, T para iluminação)."

### 5. Conclusão (15 segundos)
"O resultado é uma cena totalmente interativa onde posso controlar tanto a iluminação quanto a visualização em tempo real."

---

## 📚 Perguntas que o Professor Pode Fazer

### P: "Por que usar transpose-inverse para as normais?"
**R**: "Porque transformações não-uniformes, como escalar diferente em cada eixo, distorcem as normais. A matriz transpose-inverse garante que elas permaneçam perpendiculares à superfície após a transformação."

### P: "O que é o produto escalar (dot product) no cálculo difuso?"
**R**: "O dot product entre a normal e a direção da luz calcula o cosseno do ângulo entre eles. Quando estão alinhados (90°), o valor é máximo (1.0) e a superfície recebe mais luz. Quando perpendiculares, o valor é zero."

### P: "Por que a luz especular depende da posição da câmera?"
**R**: "Porque os reflexos especulares são direcionais - você só vê o highlight quando está no ângulo certo de reflexão. Por isso uso a direção da câmera (viewDir) no cálculo."

### P: "O que é shininess?"
**R**: "É o expoente que controla o tamanho do highlight especular. Valores altos (64, 128) criam highlights pequenos e focados, simulando superfícies muito polidas. Valores baixos (2, 4) criam highlights grandes e difusos."

### P: "Como você calculou as normais da esfera?"
**R**: "Para uma esfera centrada na origem, a normal em qualquer ponto é simplesmente o vetor de posição normalizado. Ele aponta radialmente para fora, que é exatamente perpendicular à superfície."

### P: "Por que mudou o stride de 5 para 8?"
**R**: "Porque adicionei 3 floats (nx, ny, nz) para as normais. Antes eram 5 floats (x, y, z, u, v), agora são 8 (x, y, z, nx, ny, nz, u, v)."

---

## 💪 Dicas Finais

1. **Pratique a demonstração** - Execute o programa várias vezes e pratique mostrar os controles
2. **Decore os números das linhas** - Saiba onde está cada trecho importante
3. **Entenda os conceitos** - Não apenas decore, entenda o porquê
4. **Seja confiante** - Você implementou tudo isso, sabe do que está falando!
5. **Mostre entusiasmo** - Demonstre que gostou de fazer o trabalho

**BOA SORTE NA APRESENTAÇÃO! 🚀**
