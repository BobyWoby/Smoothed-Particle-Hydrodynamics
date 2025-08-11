#pragma once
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
   public:
    float x, y, radius, velocity = 0;

    Circle();
    ~Circle();
    Circle(float xPos, float yPos, float r);

    void cleanup();
    void move(float xOffset, float yOffset);
    void render();
};
