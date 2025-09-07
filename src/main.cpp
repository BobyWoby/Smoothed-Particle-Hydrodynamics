#include <glad/gl.h>

#include <chrono>
#include <cstring>
#include <fstream>
#include <iostream>
#include <memory>
#include <system_error>
#include <vector>

#include "SPH.h"
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include "Circle.h"
#include "Kernels.h"
#include "imgui/imgui.h"
#include "imgui/imgui_impl_glfw.h"
#include "imgui/imgui_impl_opengl3.h"
#include "logging.h"

static void error_callback(int error, const char* description) {
    fprintf(stderr, "Error: %s\n", description);
}

void key_callback(GLFWwindow* window, int key, int scancode, int action,
                  int mod) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }
}

void cleanup(std::vector<Circle>& circles) {
    for (auto circle : circles) {
        circle.cleanup();
    }
}

ImGuiIO& imguiSetup(GLFWwindow* window) {
    ImGui::CreateContext();

    ImGuiIO& io = ImGui::GetIO();
    (void)io;
    io.ConfigFlags |=
        ImGuiConfigFlags_NavEnableKeyboard;  // Enable Keyboard Controls
    io.ConfigFlags |=
        ImGuiConfigFlags_NavEnableGamepad;  // Enable Gamepad Controls
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;  // Enable Docking
    io.ConfigFlags |=
        ImGuiConfigFlags_ViewportsEnable;  // Enable Multi-Viewport / Platform
                                           // Windows

    ImGui::StyleColorsDark();

    ImGuiStyle& style = ImGui::GetStyle();
    if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable) {
        style.WindowRounding = 0.0f;
        style.Colors[ImGuiCol_WindowBg].w = 1.0f;
    }

    // Setup Platform/Renderer backends
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");
    return io;
}

void renderImGui(ImGuiIO& io, float* gravity) {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    // 2. Show a simple window that we create ourselves. We use a Begin/End
    // pair to create a named window.
    {
        ImGui::Begin("Control Panel");  // Create a window called "Hello,
                                        // world!" and append into it.

        ImGui::SliderFloat(
            "float", gravity, -0.1f,
            0.0f);  // Edit 1 float using a slider from 0.0f to 1.0f
        ImGui::SameLine();

        ImGui::Text("Application average %.3f ms/frame (%.1f FPS)",
                    1000.0f / io.Framerate, io.Framerate);
        ImGui::End();
    }

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable) {
        GLFWwindow* backup_current_context = glfwGetCurrentContext();
        ImGui::UpdatePlatformWindows();
        ImGui::RenderPlatformWindowsDefault();
        glfwMakeContextCurrent(backup_current_context);
    }
}
void setupGL() {
    gladLoadGL(glfwGetProcAddress);

    glEnable(GL_DEBUG_OUTPUT);
    glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
    glDebugMessageCallback(glDebugCallback, NULL);

    glDepthFunc(GL_LESS);
    glEnable(GL_DEPTH_TEST);
}

int main() {
    glfwSetErrorCallback(error_callback);

    if (glfwInit() == GLFW_FALSE) {
        std::cerr << "Failed to init GLFW!\n";
        exit(1);
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);

    GLFWwindow* window = glfwCreateWindow(1280, 1280, "Renderer", NULL, NULL);

    glfwSetKeyCallback(window, key_callback);
    glfwMakeContextCurrent(window);

    setupGL();

    std::vector<Circle> vec;
    for (int i = 0; i < 10; i++) {
        float x = float(i) / 10.0 - 0.5;
        for (int j = 0; j < 10; j++) {
            float y = float(j) / 10.0 - 0.5;
            vec.push_back(Circle(x, y, 0.01));
        }
    }
    float velocity = 0;

    glfwSwapInterval(1);
    float gravity = -0.0001;

    ImGuiIO& io = imguiSetup(window);

    ImVec4 clear_color = ImVec4(0.45f, 0.55f, 0.60f, 1.00f);
    bool show_demo_window = true, show_another_window = false;

    Solver solver(0.001, -10, 1, 0.2, 0.9f);

    std::chrono::steady_clock::time_point lastTime =
        std::chrono::steady_clock::now();
    while (!glfwWindowShouldClose(window)) {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glfwPollEvents();
        if (glfwGetWindowAttrib(window, GLFW_ICONIFIED) != 0) {
            ImGui_ImplGlfw_Sleep(10);
            continue;
        }

        renderImGui(io, &gravity);
        std::chrono::steady_clock::time_point currentTime =
            std::chrono::steady_clock::now();
        std::chrono::duration<float> delta_time = currentTime - lastTime;
        float dt = 2 * delta_time.count();

        solver.updateDensities(vec);
        for (int i = 0; i < vec.size(); i++) {
            Circle* p = &vec.at(i);
            glm::vec2 a = solver.solveAcceleration(*p, vec);
            // std::cout << glm::length(a) << "\n";
            p->velocity += a * dt;
            glm::vec2 offset = p->velocity * dt;
            // std::cout << offset.x << ", " << offset.y << "\n";
            // p.move(offset);
            p->move(offset);

        }

        for (auto circle : vec) {
            circle.render();
        }

        glfwSwapBuffers(window);
        lastTime = currentTime;
    }

    cleanup(vec);
    glfwDestroyWindow(window);
    return 0;
}
