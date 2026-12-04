#include "moving_platform.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

using sea::MovingPlatform;

MovingPlatform::MovingPlatform(
	const Coord& top_left, const int width, const int height,
	const float travel_distance, const float speed
) : Ship(top_left, width, height), travel_distance(travel_distance) {
	if (!std::isfinite(travel_distance) || travel_distance <= 0
		|| !std::isfinite(speed) || speed <= 0) {
		throw std::invalid_argument("MovingPlatform requires positive finite distance and speed");
	}
	hspeed = speed;
}

bool MovingPlatform::has_collision(const Rect* obj) const noexcept {
	if (obj->get_bottom() == get_top()) {
		return obj->overlaps_horizontally(*this) || obj->overlaps_horizontally(*this, -last_step);
	}
	return Collisionable::has_collision(obj);
}

void MovingPlatform::move_horizontally() noexcept {
	const float next_distance = std::max(0.0f,
		std::min(travel_distance, travelled_distance + hspeed));
	const float previous_x = top_left.x;
	move_horizontal_offset(next_distance - travelled_distance);
	last_step = top_left.x - previous_x;
	travelled_distance = next_distance;
	if (travelled_distance == 0 || travelled_distance == travel_distance) {
		hspeed = -hspeed;
	}
}
