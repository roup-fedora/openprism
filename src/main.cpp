// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Roupaswa
//
// Created by Roupaswa on 22-12-2026.
//

#include <glad/glad.h>  /* Glad and GLFW includes */
#include <GLFW/glfw3.h> /* GLM include */

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <print>
#include <string>
#include <vector>

#include "camera.hpp"
#include "mesh.hpp"
#include "shader.hpp"

namespace {
Camera* g_camera = nullptr;
bool g_first_mouse = true;
float g_last_x = 400.0F;
float g_last_y = 300.0F;

void mouse_callback(
  GLFWwindow* /*window*/,
  double xpos, double ypos)
{
  if (g_camera == nullptr) {
    return;
  }
  const auto x = static_cast<float>(xpos);
  const auto y = static_cast<float>(ypos);

  if (g_first_mouse) {
    g_last_x = x;
    g_last_y = y;
    g_first_mouse = false;
  }

  g_camera->rotate(x - g_last_x, y - g_last_y);
  g_last_x = x;
  g_last_y = y;
}
}  // namespace

int main() {
  auto window_title = "Hello Triangle";

  if (glfwInit() != GLFW_TRUE) {
    std::println(stderr, "Failed to init GLFW!");
    return 1;
  }

#ifdef __APPLE__
  glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

  GLFWwindow* window = glfwCreateWindow(800, 600, window_title, nullptr, nullptr);
  if (window == nullptr) {
    std::println(stderr, "Failed to create GLFW window");
    glfwTerminate();
    return 1;
  }

  glfwMakeContextCurrent(window);
  glfwSwapInterval(1);  // vsync

  if (gladLoadGLLoader((GLADloadproc)glfwGetProcAddress) == 0) {
    std::println(stderr, "Failed to init GLAD!");
    glfwTerminate();
    return 1;
  }

  std::println("OpenGL: {}", reinterpret_cast<const char*>(glGetString(GL_VERSION)));

  glEnable(GL_DEPTH_TEST);

  const std::vector<float> vertices = load_cube();

  GLuint vao = 0;
  GLuint vbo = 0;
  glGenVertexArrays(1, &vao);
  glGenBuffers(1, &vbo);
  glBindVertexArray(vao);
  glBindBuffer(GL_ARRAY_BUFFER, vbo);
  glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(vertices.size() * sizeof(float)),
               vertices.data(), GL_STATIC_DRAW);

  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), nullptr);
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float),
                        reinterpret_cast<void*>(3 * sizeof(float)));
  glEnableVertexAttribArray(1);

  try {
    Shader shader(std::string(SHADERS_DIR) + "/basic.vert", std::string(SHADERS_DIR) + "/basic.frag");

    Camera camera(glm::vec3(0.0F, 0.0F, 3.0F));
    g_camera = &camera;

    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwSetCursorPosCallback(window, mouse_callback);

    auto lastFrame = static_cast<float>(glfwGetTime());

    while (glfwWindowShouldClose(window) == 0) {
      const auto currentFrame = static_cast<float>(glfwGetTime());
      float deltaTime = currentFrame - lastFrame;
      lastFrame = currentFrame;
      if (deltaTime > 0.1F) {
        deltaTime = 0.1F;
      }

      float forward = 0.0F;
      if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) forward += 1.0F;
      if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) forward -= 1.0F;

      float right = 0.0F;
      if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) right += 1.0F;
      if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) right -= 1.0F;

      float up = 0.0F;
      if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) up += 1.0F;
      if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) up -= 1.0F;

      const bool shift = glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS ||
                         glfwGetKey(window, GLFW_KEY_RIGHT_SHIFT) == GLFW_PRESS;
      const bool ctrl = glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS ||
                        glfwGetKey(window, GLFW_KEY_RIGHT_CONTROL) == GLFW_PRESS;

      constexpr float kBaseSpeed = 2.5F;
      if (shift) {
        camera.set_speed(kBaseSpeed * 3.0F);
      } else if (ctrl) {
        camera.set_speed(kBaseSpeed * 0.3F);
      } else {
        camera.set_speed(kBaseSpeed);
      }

      camera.move(forward, right, up, deltaTime);

      if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
      }

      glClearColor(0.04F, 0.04F, 0.05F, 1.0F);
      glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

      const auto t = static_cast<float>(glfwGetTime());
      auto model = glm::mat4(1.0F);
      model = glm::rotate(model, t, glm::vec3(0.5F, 1.0F, 0.5F));

      const glm::mat4 view = camera.view();
      const glm::mat4 proj = glm::perspective(glm::radians(45.0F),
                                              800.0F / 600.0F,
                                              0.1F, 100.0F);

      shader.use();
      shader.set_mat4("uModel", glm::value_ptr(model));
      shader.set_mat4("uView", glm::value_ptr(view));
      shader.set_mat4("uProj", glm::value_ptr(proj));

      glBindVertexArray(vao);
      glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(vertices.size() / 6));

      glfwSwapBuffers(window);
      glfwPollEvents();
    }
  } catch (const std::exception& e) {
    std::println(stderr, "Error: {}", e.what());
  }

  glDeleteVertexArrays(1, &vao);
  glDeleteBuffers(1, &vbo);
  glfwDestroyWindow(window);
  glfwTerminate();
  return 0;
}