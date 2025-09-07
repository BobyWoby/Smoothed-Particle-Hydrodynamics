#pragma once
#include <glm/glm.hpp>
#include <vector>

#include "Shader.h"
#include "logging.h"

class Circle {
   private:
    std::vector<float> vertices;
    unsigned int vao, ibo;
    Shader shader;
    std::vector<unsigned int> indices;

    void updateVertexArray();
    void checkWalls();

   public:
    float x, y, radius, mass = 1.0, density = 1.0;
    glm::vec2 velocity;

    Circle();
    ~Circle();
    Circle(float xPos, float yPos, float r);
    Circle(float xPos, float yPos, float r, glm::vec2 v, float m);

    void cleanup();
    void move(float xOffset, float yOffset);
    void move(glm::vec2 offset);
    void setPosition(float xPos, float yPos);
    void render();
};
