#include "mario.hpp"

#include "map_movable.hpp"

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
