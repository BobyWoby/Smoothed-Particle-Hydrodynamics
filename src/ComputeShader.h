#pragma once

#include <glm/glm.hpp>
#include <string>
#include <unordered_map>
#include <vector>
class ComputeShader {
   private:
    unsigned int ssbo;

   public:
    unsigned int m_rendererId;
    ComputeShader(const std::string &filepath);
    void run();

    void uniform3f(const std::string &name, float val1, float val2, float val3);
    void bindSSBO(int location, std::vector<glm::vec3> data);
};
