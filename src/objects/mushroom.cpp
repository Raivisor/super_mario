#include "mushroom.hpp"

using sea::Mushroom;

Mushroom::Mushroom(const Coord& top_left, const int width, const int height, std::mt19937& gen)
	: RectMapMovableAdapter(top_left, width, height), Collectable(Bonus{50, make_mushroom_bonus(gen)}) {
	vspeed = 0;
	hspeed = 0.2f;
}

sea::Rect Mushroom::get_rect() const noexcept {
	return {top_left, width, height};
}

sea::Speed Mushroom::get_speed() const noexcept {
	return {vspeed, hspeed};
}

void Mushroom::move_vertically() noexcept {
	if (!on_platform) {
		Movable::move_vertically();
	}
	on_platform = false;
	platform_step = 0;
}

void Mushroom::process_horizontal_static_collision(Rect*) noexcept {
	move_horizontal_offset(-platform_step);
	platform_step = 0;
	hspeed = -hspeed;
	move_horizontally();
}

void Mushroom::process_mario_collision(Collisionable*) noexcept {
	kill();
}

void Mushroom::process_vertical_static_collision(Rect*) noexcept {
	if (vspeed > 0) {
		top_left.y -= vspeed;
		vspeed = 0;
	}
}

void Mushroom::process_moving_platform(Collisionable* platform) noexcept {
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

sea::MushroomBonus Mushroom::make_mushroom_bonus(std::mt19937& gen) noexcept {
	sea::MushroomBonus bonus;
	bonus.poison = std::uniform_int_distribution<int>{1, 4}(gen) == 1;
	if (bonus.poison) {
		bonus.bonus_speed = std::uniform_real_distribution<float>{0.45f, 0.60f}(gen);
		bonus.bonus_jump = std::uniform_real_distribution<float>{0.65f, 0.85f}(gen);
	} else {
		bonus.bonus_scale = std::uniform_real_distribution<float>{1.25f, 1.65f}(gen);
		bonus.bonus_speed = std::uniform_real_distribution<float>{1.15f, 1.40f}(gen);
		bonus.bonus_jump = std::uniform_real_distribution<float>{1.05f, 1.20f}(gen);
	}
	return bonus;
}
