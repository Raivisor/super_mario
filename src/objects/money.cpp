#include "money.hpp"

#include "map_movable.hpp"

#include <optional>

using sea::Money;

Money::Money(const Coord& top_left, const int width, const int height) 
	: RectMapMovableAdapter(top_left, width, height), Collectable(Bonus{100, std::nullopt}) {
	vspeed = 0;
	hspeed = 0.2;
}

sea::Rect Money::get_rect() const noexcept {
	return {top_left, width, height};
}

sea::Speed Money::get_speed() const noexcept {
	return {vspeed, hspeed};
}

void Money::move_vertically() noexcept {
	if (!on_platform) {
		Movable::move_vertically();
	}
	on_platform = false;
	platform_step = 0;
}

void Money::process_horizontal_static_collision(Rect* obj) noexcept {
	move_horizontal_offset(-platform_step);
	platform_step = 0;
	hspeed = -hspeed;
	move_horizontally();
}

void Money::process_mario_collision(Collisionable*) noexcept {
	kill();
}

void Money::process_vertical_static_collision(Rect* obj) noexcept {
	// Деньги могут свалиться с корабля: Кто не поймал, тот не успел. 
	
	// Особенность модели вертикального передвижения в игре.
	if (vspeed > 0) {
		top_left.y -= vspeed;
		vspeed = 0;
	}
}

void Money::process_moving_platform(Collisionable* platform) noexcept {
	if (on_platform) {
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
