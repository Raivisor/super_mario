#include "mario.hpp"

#include <algorithm>
#include <cmath>

#include "map_movable.hpp"

using sea::Mario;

Mario::Mario(const Coord& top_left, const int width, const int height) 
	: Movable(top_left, width, height, 0, 0), original_width(width), original_height(height) {}

sea::Rect Mario::get_rect() const noexcept {
	return {top_left, width, height};
}

sea::Speed Mario::get_speed() const noexcept {
	return {vspeed, hspeed};
}

float Mario::get_walk_step() const noexcept {
	return MapMovable::MAP_STEP * mushroom_bonus.bonus_speed;
}

void Mario::jump() noexcept {
	if (vspeed == 0) {
		vspeed = JUMP_SPEED * mushroom_bonus.bonus_jump;
	}
}

void Mario::move_map_left() noexcept {
	move_horizontal_offset(sea::MapMovable::MAP_STEP);
}

void Mario::move_map_right() noexcept {
	move_horizontal_offset(-sea::MapMovable::MAP_STEP);
}

void Mario::process_moving_platform(Collisionable* platform) noexcept {
	if (on_platform || vspeed < 0) {
		return;
	}
	const Rect surface = platform->get_rect();
	const float bottom = top_left.y + height;
	const float top = surface.get_top();
	const float dx = platform->get_speed().h;
	if (vspeed == 0 && get_bottom() == top && overlaps_horizontally(surface, -dx)) {
		platform_step = dx;
		move_horizontal_offset(dx);
	} else if (bottom < top || bottom - vspeed > top + 0.5f || !overlaps_horizontally(surface)) {
		return;
	}
	top_left.y = top - height;
	vspeed = 0;
	on_platform = true;
}

void Mario::process_collectable_collision(const Bonus& bonus,
	std::chrono::steady_clock::time_point now, const std::vector<Rect*>& obstacles) noexcept {
	if (bonus.mushroom_effect) {
		apply_mushroom_bonus(*bonus.mushroom_effect, now, obstacles);
	}
}

void Mario::update_mushroom_bonus(std::chrono::steady_clock::time_point now) noexcept {
	if (!mushroom_bonus_active || now < mushroom_bonus_end) {
		return;
	}

	mushroom_bonus = {};
	mushroom_bonus_active = false;
	resize(original_width, original_height);
}

void Mario::move_vertically() noexcept {
	if (!on_platform || vspeed != 0) {
		Movable::move_vertically();
	}
	on_platform = false;
	platform_step = 0;
}

void Mario::process_horizontal_static_collision(Rect*) noexcept {
	move_horizontal_offset(-platform_step);
	platform_step = 0;
	hspeed = -hspeed;
	move_horizontally();
}

void Mario::process_mario_collision(Collisionable* mario) noexcept {}

void Mario::process_vertical_static_collision(Rect* obj) noexcept {
	if (vspeed > 0) {
		// Марио упал на корабль.
		top_left.y -= vspeed;
	} else if (vspeed < 0) {
		// Марио ударился головой о полку и после этого должен падать вниз.
		top_left.y -= vspeed;
	}
	vspeed = 0;
}

void Mario::resize(int new_width, int new_height) noexcept {
	top_left.y += height - new_height;
	width = new_width;
	height = new_height;
}

void Mario::apply_mushroom_bonus(const MushroomBonus& bonus,
	std::chrono::steady_clock::time_point now, const std::vector<Rect*>& obstacles) noexcept {
	mushroom_bonus = bonus;
	mushroom_bonus_end = now + std::chrono::seconds{10};
	mushroom_bonus_active = true;

	if (bonus.poison) {
		resize(original_width, original_height);
	} else {
		const int new_width = std::max(1, static_cast<int>(std::lround(original_width * bonus.bonus_scale)));
		const int new_height = std::max(1, static_cast<int>(std::lround(original_height * bonus.bonus_scale)));
		Mario grown = *this;
		grown.resize(new_width, new_height);
		const bool blocked = std::any_of(obstacles.begin(), obstacles.end(),
			[&grown](const Rect* obstacle) { return grown.has_collision(obstacle); });
		resize(blocked ? original_width : new_width, blocked ? original_height : new_height);
	}
}
