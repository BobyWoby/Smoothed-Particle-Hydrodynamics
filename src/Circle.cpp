#include "Circle.h"

#include <strings.h>

#include <cmath>
#include <iostream>

#include "Shader.h"
#define CIRCLE_POINTS 10

constexpr float increment = 2.0 * M_PI / CIRCLE_POINTS;
Circle::Circle(float xPos, float yPos, float r, glm::vec2 v, float m)
    : x(xPos), y(yPos), radius(r), velocity(v), mass(m) {
    std::vector<float> positions;
    positions.reserve(2 * (CIRCLE_POINTS + 1));
    positions.push_back(x);
    positions.push_back(y);

    // y = sin(theta)
    // x = cos(theta)
    for (float theta = 0; theta < 2.0 * M_PI; theta += increment) {
        float xTmp = x + r * std::cos(theta);
        float yTmp = y + r * std::sin(theta);
        positions.push_back(xTmp);
        positions.push_back(yTmp);
    }
    unsigned int buf;
    glGenBuffers(1, &buf);
    glBindBuffer(GL_ARRAY_BUFFER, buf);
    glBufferData(GL_ARRAY_BUFFER, positions.size() * sizeof(positions.at(0)),
                 positions.data(), GL_STATIC_DRAW);

    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), 0);

    for (int i = 0; i <= CIRCLE_POINTS; i++) {
        indices.push_back(i);
    }
    indices.push_back(1);

    glGenBuffers(1, &ibo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int),
                 indices.data(), GL_STATIC_DRAW);

    shader = Shader("./res/shaders/Basic.vert", "./res/shaders/Basic.frag");
}
Circle::Circle(float xPos, float yPos, float r)
    : Circle(xPos, yPos, r, glm::vec2(0), 1.0) {}

/**
 * @brief move the circle with an offset
 *
 * @param x dx
 * @param y dy
 */
void Circle::move(float xOffset, float yOffset) {
    x += xOffset;
    y += yOffset;
    checkWalls();
    updateVertexArray();
}

void Circle::move(glm::vec2 offset) {
    x += offset.x;
    y += offset.y;
    checkWalls();
    updateVertexArray();
}

void Circle::setPosition(float xPos, float yPos) {
    x = xPos;
    y = yPos;
    checkWalls();
    updateVertexArray();
}

void Circle::updateVertexArray() {
    std::vector<float> positions;
    positions.reserve(2 * (CIRCLE_POINTS + 1));
    positions.push_back(x);
    positions.push_back(y);

    // y = sin(theta)
    // x = cos(theta)
    for (float theta = 0; theta < 2.0 * M_PI; theta += increment) {
        float xTmp = x + radius * std::cos(theta);
        float yTmp = y + radius * std::sin(theta);
        positions.push_back(xTmp);
        positions.push_back(yTmp);
    }
    unsigned int buf;
    glGenBuffers(1, &buf);
    glBindBuffer(GL_ARRAY_BUFFER, buf);
    glBufferData(GL_ARRAY_BUFFER, positions.size() * sizeof(positions.at(0)),
                 positions.data(), GL_STATIC_DRAW);

    glBindVertexArray(vao);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), 0);
}

void Circle::checkWalls(){
    if(x > 1.0){
        x = 1.0;
        velocity.x *= -1;
        updateVertexArray();
    } else if(x < -1.0){
        x = -1.0;
        velocity.x *= -1;
    }
    if(y > 1.0){
        y = 1.0;
        velocity.y *= -1;
    } else if(y < -1.0){
        y = -1.0;
        velocity.y *= -1;
    }
}

void Circle::render() {
    shader.Bind();
    glBindVertexArray(vao);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo);

    glDrawElements(GL_TRIANGLE_FAN, indices.size(), GL_UNSIGNED_INT, NULL);
    // glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, NULL);
}
void Circle::cleanup() {
    shader.Delete();
    glDeleteBuffers(1, &vao);
    glDeleteBuffers(1, &ibo);
}

Circle::~Circle() {
}
