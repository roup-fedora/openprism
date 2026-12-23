// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Roupaswa
//
// Created by Roupaswa on 22-12-2026.
//

#pragma once

#ifndef OPENPRISM_SHADER_HPP
#define OPENPRISM_SHADER_HPP

#include <glad/glad.h>
#include <string_view>

class Shader {
public:
	Shader(std::string_view vert_path, std::string_view frag_path);
	~Shader();

	Shader(const Shader&) = delete;
	Shader& operator=(const Shader&) = delete;
	Shader(Shader&& other) noexcept;
	Shader& operator=(Shader&& other) noexcept;

	void use() const {glUseProgram(program_); };
	void set_mat4(std::string_view name, const float *data) const;

private:
	GLuint program_ = 0;

	static GLuint compile(GLenum type, std::string_view path);
};

#endif //OPENPRISM_SHADER_HPP