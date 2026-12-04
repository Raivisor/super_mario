#include "mario.hpp"

#include "map_movable.hpp"

#include <algorithm>

using sea::Mario;

Mario::Mario(const Coord& top_left, const int width, const int height) 
	: Movable(top_left, width, height, 0, 0) {}

sea::Rect Mario::get_rect() const noexcept {
	return {top_left, width, height};
}

sea::Speed Mario::get_speed() const noexcept {
	return {vspeed, hspeed};
}

void Mario::move_map_left() noexcept {
	move_horizontal_offset(sea::MapMovable::MAP_STEP);
}

void Mario::move_map_right() noexcept {
	move_horizontal_offset(-sea::MapMovable::MAP_STEP);
}

void Mario::process_horizontal_static_collision(Rect* obj) noexcept {
	hspeed = -hspeed;
	move_horizontally();
}

void Mario::process_mario_collision(Collisionable* mario) noexcept {}

void Mario::process_vertical_static_collision(Rect* obj) noexcept {
	if (vspeed > 0) {
		top_left.y -= vspeed;
	} else if (vspeed < 0) {
		top_left.y -= vspeed;
	}
	vspeed = 0;
}

bool Mario::try_resolve_vertical_contact(Rect* obstacle, bool moving_support) noexcept {
	if (moving_support && vspeed > 0) {
		const float support_top = obstacle->get_top();
		const float bottom = get_y() + height;
		constexpr float rounding_margin = 0.5f;
		if (bottom - vspeed <= support_top + rounding_margin && bottom >= support_top
			&& get_right() > obstacle->get_left() && get_left() < obstacle->get_right()) {
			top_left.y = support_top - height;
			vspeed = 0;
			return true;
		}
	}
	return Collisionable::try_resolve_vertical_contact(obstacle, moving_support);
}

void Mario::apply_support_motion(
	const Rect& previous_bounds,
	const Rect& support,
	float dx,
	std::vector<Rect*>& obstacles
) noexcept {
	if (!is_active() || vspeed != 0 || get_bottom() != previous_bounds.get_top()
		|| get_right() <= previous_bounds.get_left()
		|| get_left() >= previous_bounds.get_right()) {
		return;
	}

	const float mario_right = get_x() + width;
	for (const Rect* obstacle: obstacles) {
		if (obstacle == &support || get_y() >= obstacle->get_bottom()
			|| get_y() + height <= obstacle->get_top()) {
			continue;
		}
		if (dx > 0 && obstacle->get_right() > get_x()) {
			dx = std::min(dx, std::max(0.0f,
				obstacle->get_left() - mario_right));
		} else if (dx < 0 && obstacle->get_left() < mario_right) {
			dx = std::max(dx, std::min(0.0f,
				obstacle->get_right() - get_x()));
		}
	}
	move_horizontal_offset(dx);
}
