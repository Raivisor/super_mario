#include "enemy.hpp"

#include "map_movable.hpp"

#include <cmath>

using sea::Enemy;

Enemy::Enemy(const Coord& top_left, const int width, const int height) 
	: BaseEnemy(top_left, width, height) {
	vspeed = 0;
	hspeed = 0.2;
}

void Enemy::process_horizontal_static_collision(Rect* obj) noexcept {
	hspeed = -hspeed;
	move_horizontally();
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

void Enemy::process_platform_landing(Rect* support) noexcept {
	const float next_x = get_x() + hspeed;
	if (std::round(next_x + width) <= support->get_left()
		|| std::round(next_x) >= support->get_right()) {
		hspeed = -hspeed;
	}
	land_on(*support);
}
