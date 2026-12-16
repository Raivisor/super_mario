#include "enemy.hpp"

#include "map_movable.hpp"

using sea::Enemy;

Enemy::Enemy(const Coord& top_left, const int width, const int height) 
	: BaseEnemy(top_left, width, height) {
	vspeed = 0;
	hspeed = 0.2;
}

void Enemy::move_horizontally() noexcept {
	if (!riding_platform || !is_active()) {
		Movable::move_horizontally();
	}
}

void Enemy::move_vertically() noexcept {
	if (!on_platform || !is_active()) {
		riding_platform = nullptr;
		Movable::move_vertically();
	}
	on_platform = false;
	platform_step = 0;
}

void Enemy::process_moving_platform(Collisionable* platform) noexcept {
	if (on_platform || vspeed < 0 || (riding_platform && riding_platform != platform)) {
		return;
	}

	const Rect surface = platform->get_rect();
	const float top = surface.get_top();
	const float bottom = top_left.y + height;
	const float shift = platform->get_speed().h;
	const bool standing = vspeed == 0 && get_bottom() == top
		&& overlaps_horizontally(surface, -shift);
	if (!standing && (bottom < top || bottom - vspeed > top + 0.5f
		|| !overlaps_horizontally(surface))) {
		return;
	}

	if (standing) {
		platform_step = shift;
		move_horizontal_offset(shift);
	}
	if (riding_platform) {
		if (!overlaps_horizontally(surface, -hspeed)) {
			hspeed = -hspeed;
		}
		Movable::move_horizontally();
	}

	top_left.y = top - height;
	vspeed = 0;
	riding_platform = platform;
	on_platform = true;
}

void Enemy::process_horizontal_static_collision(Rect*) noexcept {
	move_horizontal_offset(-platform_step);
	platform_step = 0;
	hspeed = -hspeed;
	Movable::move_horizontally();
}

void Enemy::process_vertical_static_collision(Rect* obj) noexcept {
	// Проверка: не свалился ли враг с корабля. 
	// Т.е., если он на краю, то он должен разверуться 
	// и побежать в обратную сторону.
	top_left.x += hspeed;
	if (!has_collision(obj)) {
		process_horizontal_static_collision(obj);
	} else {
		top_left.x -= hspeed;
	}
	
	// Особенность модели вертикального передвижения в игре.
	if (vspeed > 0) {
		top_left.y -= vspeed;
		vspeed = 0;
	}
}
