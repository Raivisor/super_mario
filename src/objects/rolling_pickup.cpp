#include "rolling_pickup.hpp"

using sea::RollingPickup;

RollingPickup::RollingPickup(const Coord& top_left, int width, int height, Bonus bonus)
	: RectMapMovableAdapter(top_left, width, height), Collectable(bonus) {
	hspeed = 0.2f;
}

sea::Rect RollingPickup::get_rect() const noexcept {
	return {top_left, width, height};
}

sea::Speed RollingPickup::get_speed() const noexcept {
	return {vspeed, hspeed};
}

void RollingPickup::move_vertically() noexcept {
	if (!on_platform) {
		Movable::move_vertically();
	}
	on_platform = false;
	platform_step = 0;
}

void RollingPickup::process_horizontal_static_collision(Rect*) noexcept {
	move_horizontal_offset(-platform_step);
	platform_step = 0;
	hspeed = -hspeed;
	move_horizontally();
}

void RollingPickup::process_mario_collision(Collisionable*) noexcept {
	kill();
}

void RollingPickup::process_vertical_static_collision(Rect*) noexcept {
	// Деньги могут свалиться с корабля: Кто не поймал, тот не успел.

	// Особенность модели вертикального передвижения в игре.
	if (vspeed > 0) {
		top_left.y -= vspeed;
		vspeed = 0;
	}
}

void RollingPickup::process_moving_platform(Collisionable* platform) noexcept {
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
