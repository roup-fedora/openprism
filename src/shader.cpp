// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Roupaswa
//
// Created by Roupaswa on 22-12-2026.
//
#include "shader.hpp"

#include <array>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {
struct ShaderGuard {
  GLuint id = 0;
  explicit ShaderGuard(GLuint shader) : id(shader) {}
  ~ShaderGuard() {
    if (id != 0) {
      glDeleteShader(id);
    }
  }
  ShaderGuard(const ShaderGuard&) = delete;
  ShaderGuard& operator=(const ShaderGuard&) = delete;
  ShaderGuard(ShaderGuard&&) = delete;
  ShaderGuard& operator=(ShaderGuard&&) = delete;
};

std::string read_file(std::string_view path) {
  std::ifstream file{std::string(path)};
  if (!file) {
    throw std::runtime_error("Failed to open shader: " + std::string(path));
  }
  std::stringstream ss;
  ss << file.rdbuf();
  return ss.str();
}
}  // namespace

GLuint Shader::compile(GLenum type, std::string_view path) {
  const std::string source = read_file(path);
  const char* src = source.c_str();

  GLuint shader = glCreateShader(type);
  glShaderSource(shader, 1, &src, nullptr);
  glCompileShader(shader);

  GLint ok = 0;
  glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
  if (ok == GL_FALSE) {
    std::array<char, 1024> log{};
    glGetShaderInfoLog(shader, static_cast<GLsizei>(log.size()), nullptr, log.data());
    glDeleteShader(shader);
    throw std::runtime_error("Shader compile error (" + std::string(path) + "):\n" + log.data());
  }
  return shader;
}

Shader::Shader(std::string_view vert_path, std::string_view frag_path) {
  const ShaderGuard vert{compile(GL_VERTEX_SHADER, vert_path)};
  const ShaderGuard frag{compile(GL_FRAGMENT_SHADER, frag_path)};

  program_ = glCreateProgram();
  glAttachShader(program_, vert.id);
  glAttachShader(program_, frag.id);
  glLinkProgram(program_);

  GLint ok = 0;
  glGetProgramiv(program_, GL_LINK_STATUS, &ok);
  if (ok == GL_FALSE) {
    std::array<char, 1024> log{};
    glGetProgramInfoLog(program_, static_cast<GLsizei>(log.size()), nullptr, log.data());
    glDeleteProgram(program_);
    program_ = 0;
    throw std::runtime_error(std::string("Program link error:\n") + log.data());
  }
}

Shader::~Shader() {
  if (program_ != 0) {
    glDeleteProgram(program_);
  }
}

Shader::Shader(Shader&& other) noexcept : program_(other.program_) {
  other.program_ = 0;
}

Shader& Shader::operator=(Shader&& other) noexcept {
  if (this != &other) {
    if (program_ != 0) {
      glDeleteProgram(program_);
    }
    program_ = other.program_;
    other.program_ = 0;
  }
  return *this;
}

void Shader::set_mat4(std::string_view name, const float* data) const {
  const GLint loc = glGetUniformLocation(program_, std::string(name).c_str());
  glUniformMatrix4fv(loc, 1, GL_FALSE, data);
}