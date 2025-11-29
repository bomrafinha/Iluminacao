// Plate.cpp
#include "Plate.h"

Plate::Plate(glm::vec3 pos, glm::vec3 rot, glm::vec3 scl, float ang)
    : Object(pos, rot, scl), angle(ang) {
    init();
}

void Plate::init() {

    float vertices[] = {
        // positions          // normals           // tex coords
        // back face
       -0.5f, -0.025f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 1.0f,
        0.5f, -0.025f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 1.0f,
        0.5f,  0.025f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 0.0f,
       -0.5f,  0.025f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 0.0f,
        // front face
       -0.5f, -0.025f,  0.5f,  0.0f,  0.0f,  1.0f,  0.0f, 0.0f,
        0.5f, -0.025f,  0.5f,  0.0f,  0.0f,  1.0f,  1.0f, 0.0f,
        0.5f,  0.025f,  0.5f,  0.0f,  0.0f,  1.0f,  1.0f, 1.0f,
       -0.5f,  0.025f,  0.5f,  0.0f,  0.0f,  1.0f,  0.0f, 1.0f,
        // left face
       -0.5f, -0.025f, -0.5f, -1.0f,  0.0f,  0.0f,  1.0f, 1.0f,
       -0.5f,  0.025f, -0.5f, -1.0f,  0.0f,  0.0f,  1.0f, 0.0f,
       -0.5f,  0.025f,  0.5f, -1.0f,  0.0f,  0.0f,  0.0f, 0.0f,
       -0.5f, -0.025f,  0.5f, -1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
        // right face
        0.5f, -0.025f, -0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
        0.5f,  0.025f, -0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 0.0f,
        0.5f,  0.025f,  0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 0.0f,
        0.5f, -0.025f,  0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 1.0f,
        // top face
       -0.5f,  0.025f, -0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 1.0f,
        0.5f,  0.025f, -0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 1.0f,
        0.5f,  0.025f,  0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 0.0f,
       -0.5f,  0.025f,  0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 0.0f,
        // bottom face
       -0.5f, -0.025f, -0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 0.0f,
        0.5f, -0.025f, -0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 0.0f,
        0.5f, -0.025f,  0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 1.0f,
       -0.5f, -0.025f,  0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 1.0f
    };

    unsigned int indices[] = {
        0,1,2, 2,3,0,        // back
        4,5,6, 6,7,4,        // front
        8,9,10, 10,11,8,     // left
        12,13,14, 14,15,12,  // right
        16,17,18, 18,19,16,  // top
        20,21,22, 22,23,20   // bottom
    };

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // position attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // normal attribute
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    // tex coords attribute
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);
}

void Plate::draw(Shader &shader, glm::mat4 model) {

    model = glm::translate(model, position);
    model = glm::scale(model, scale);
    model = glm::rotate(model, angle, rotation);

    //std::cout << "Rotation : (" << rotation.x << "," << rotation.y << "," << rotation.z << ")"<< std::endl;
    //std::cout << "Ângulo : " << angle << std::endl;

    //model = glm::rotate(model, 45.0f, glm::vec3(0.0f, 0.0f, 1.0f));


    shader.setMat4("model", model);

    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}
