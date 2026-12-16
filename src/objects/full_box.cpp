#include "full_box.hpp"

#include <random>

using sea::FullBox;

FullBox::FullBox(
	const Coord& top_left, 
	const int width, const int height,
	UIFactory* ui_factory
) : Box(top_left, width, height), ui_factory(ui_factory) {}

sea::Rect FullBox::get_rect() const noexcept {
	return {top_left, width, height};
}

sea::Speed FullBox::get_speed() const noexcept {
	return {0, 0};
}

void FullBox::process_horizontal_static_collision(Rect* obj) noexcept {}

void FullBox::process_mario_collision(Collisionable* mario) noexcept {
	if (!is_active() || mario->get_speed().v >= 0) {
		return;
	}

	static std::mt19937 gen{std::random_device{}()};
	std::bernoulli_distribution spawn_mushroom{0.25};

	const Coord spawn{top_left.x, top_left.y - 3};
	kill();

	if(spawn_mushroom(gen)) {
		ui_factory->create_mushroom(spawn, 3, 2);
	} else {
		ui_factory->create_money(spawn, 3, 2);
	}
}

void FullBox::process_vertical_static_collision(Rect* obj) noexcept {}
