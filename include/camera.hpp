// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Roupaswa
//
// Created by Roupaswa on 23-12-2026.
//

#pragma once
#include <glm/vec3.hpp>
#include <glm/fwd.hpp>

class Camera {
public:
  explicit Camera(glm::vec3 pos = {0.0F, 0.0F, 3.0F},
                  glm::vec3 up = {0.0F, 1.0F, 0.0F},
                  float yaw = -90.0F,
                  float pitch = 0.0F);

  [[nodiscard]] glm::mat4 view() const;
  [[nodiscard]] glm::vec3 position() const { return pos_; }

  void move(float forward, float right, float up, float delta_time);
  void rotate(float dx, float dy);

  void set_speed(float s) { speed_ = s; }
  [[nodiscard]] float speed() const { return speed_; }

private:
  void update_vectors();

  glm::vec3 pos_{};
  glm::vec3 front_{0.0F, 0.0F, -1.0F};
  glm::vec3 up_{};
  glm::vec3 right_{};
  glm::vec3 world_up_{};

  float yaw_{-90.0F};
  float pitch_{0.0F};
  float speed_{2.5F};
  float sensitivity_{0.1F};
};

//OPENPRISM_CAMERA_HPP