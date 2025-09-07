#include "ComputeShader.h"

#include <glad/gl.h>

#include <iostream>

#include "common.h"

ComputeShader::ComputeShader(const std::string &filepath) {
    std::string src = fromFile(filepath);

    m_rendererId = glCreateProgram();
    unsigned int compute;
    glCreateShader(GL_COMPUTE_SHADER);

    const char *c_src = src.c_str();
    glShaderSource(compute, 1, &c_src, NULL);
    glCompileShader(compute);
    int compile_status;

    glGetShaderiv(compute, GL_COMPILE_STATUS, &compile_status);

    if (compile_status == GL_FALSE) {
        // failed to compile
        int log_length = 0;
        char msg[1024];
        glGetShaderInfoLog(compute, 1024, &log_length, msg);
        std::cout << "Failed to compile compute shader!\n";
        std::cout << msg << "\n";
        glDeleteShader(compute);
    }

    glAttachShader(m_rendererId, compute);
    glLinkProgram(m_rendererId);
    glDeleteShader(compute);
}

void ComputeShader::bindSSBO(int location, std::vector<glm::vec3> data) {
    glGenBuffers(1, &ssbo);
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, ssbo);
    glBufferData(GL_SHADER_STORAGE_BUFFER, data.size() * sizeof(data.at(0)),
                 data.data(), GL_STATIC_DRAW);
}

void ComputeShader::run() {
    glUseProgram(m_rendererId);
    glDispatchCompute(100, 1, 1);
    glMemoryBarrier(GL_ALL_BARRIER_BITS);
}

void ComputeShader::uniform3f(const std::string &name, float val1, float val2,
                       float val3) {
    glUniform3f(glGetUniformLocation(m_rendererId, name.c_str()), val1, val2,
                val3);
}

