// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Roupaswa
//
// Created by Roupaswa on 22-12-2026.
//
#include "mesh.hpp"

#include <cstdio>
#include <stdexcept>
#include <string>

namespace {
std::string cube_path() {
#ifdef ASSETS_DIR
	return std::string(ASSETS_DIR) + "/cube.verts";
#else
	return "assets/cube.verts";
#endif
}
}

std::vector<float> load_cube() {
	const std::string path = cube_path();
	std::FILE* fp = std::fopen(path.c_str(), "r");
	if (fp == nullptr) {
		throw std::runtime_error("Failed to open mesh file: " + path);
	}

	std::vector<float> out;
	out.reserve(36 * 6);

	char line[256];
	while (std::fgets(line, sizeof(line), fp) != nullptr) {
		// Skip comments and blank lines
		char* p = line;
		while (*p == ' ' || *p == '\t') ++p;
		if (*p == '#' || *p == '\n' || *p == '\r' || *p == '\0') continue;

		const char* cursor = p;
		while (true) {
			char* end = nullptr;
			const float v = std::strtof(cursor, &end);
			if (end == cursor) {
				break;  // no more numbers on this line
			}
			out.push_back(v);
			cursor = end;
		}
	}

	std::fclose(fp);
	return out;
}