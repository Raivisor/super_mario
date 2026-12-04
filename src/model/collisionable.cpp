#include "collisionable.hpp"
#include "movable.hpp"

using sea::Collisionable;

bool Collisionable::has_collision(Rect* obj) const noexcept {
	Rect myself = get_rect();
	return (
		myself.get_right() > obj->get_left() &&
		myself.get_left() < obj->get_right() && 
		myself.get_bottom() > obj->get_top() && 
		myself.get_top() < obj->get_bottom()
	);
}

bool Collisionable::is_active() const noexcept {
	return is_active_;
}

void Collisionable::kill() noexcept {
	is_active_ = false;
}

void Collisionable::process_platform_collision(float dx) noexcept {
	if (Movable* rider = platform_rider()) {
		rider->move_horizontal_offset(dx);
	}
}

void Collisionable::process_platform_landing(Rect* support) noexcept {
	if (Movable* rider = platform_rider()) {
		rider->land_on(*support);
	}
}
