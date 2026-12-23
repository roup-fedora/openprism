// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Roupaswa
//
// Created by Roupaswa on 22-12-2026.
//

#include "camera.hpp"

#include <glm/gtc/matrix_transform.hpp>
#include <cmath>

Camera::Camera(glm::vec3 pos, glm::vec3 up, float yaw, float pitch)
		: pos_(pos), world_up_(up), yaw_(yaw), pitch_(pitch) {
	update_vectors();
}

glm::mat4 Camera::view() const {
	return glm::lookAt(pos_, pos_ + front_, up_);
}

void Camera::move(float forward, float right, float up, float delta_time) {
	const float velocity = speed_ * delta_time;
	pos_ += front_ * (forward * velocity);
	pos_ += right_ * (right * velocity);
	pos_ += world_up_ * (up * velocity);
}

void Camera::rotate(float dx, float dy) {
	yaw_   += dx * sensitivity_;
	pitch_ -= dy * sensitivity_;

	if (pitch_ >  89.0F) pitch_ =  89.0F;
	if (pitch_ < -89.0F) pitch_ = -89.0F;

	update_vectors();
}

void Camera::update_vectors() {
	const float yaw_r   = glm::radians(yaw_);
	const float pitch_r = glm::radians(pitch_);

	const glm::vec3 f{
		std::cos(yaw_r) * std::cos(pitch_r),
		std::sin(pitch_r),
		std::sin(yaw_r) * std::cos(pitch_r),
};
	front_ = glm::normalize(f);

	right_ = glm::normalize(glm::cross(front_, world_up_));
	up_    = glm::normalize(glm::cross(right_, front_));
}