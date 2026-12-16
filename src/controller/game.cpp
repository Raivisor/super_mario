#include "game.hpp"

#include <algorithm>

using sea::Game;

Game::Game() {}

void Game::add_collisionable(Collisionable* obj) {
	collisionable_objs.push_back(obj);
}

void Game::add_map_movable(MapMovable* obj) {
	map_movable_objs.push_back(obj);
}

void Game::add_mario(Mario* obj) {
	mario = obj;
}

void Game::add_movable(Movable* obj) {
	movable_objs.push_back(obj);
}

void Game::add_static_obj(Rect* obj) {
	static_objs.push_back(obj);
}

void Game::add_moving_platform(Collisionable* obj) {
	moving_platforms.push_back(obj);
}

void Game::add_platform_rider(PlatformRider* rider) {
	platform_riders.push_back(rider);
}

void Game::add_mushroom(Mushroom* mushroom) {
	mushrooms.push_back(mushroom);
}

void Game::check_horizontally_static_collisions() noexcept {
	for (Collisionable* obj: collisionable_objs) {
		for (Rect* static_obj: static_objs) {
			if (obj->has_collision(static_obj)) {
				obj->process_horizontal_static_collision(static_obj);
				break;
			}
		}
	}
}

void Game::check_mario_collision() {
	for (int i = 0; i < collisionable_objs.size(); i++) {
		Collisionable* obj = collisionable_objs[i];
		if (obj->has_collision(mario)) {
			obj->process_mario_collision(mario);
			if (!mario->is_active()) {
				break;
			} else if (!obj->is_active()) {
				collisionable_objs[i] = collisionable_objs.back();
				collisionable_objs.pop_back();
				i--;
			}
		}
	}
}

bool Game::check_static_collisions(Collisionable* obj) const noexcept {
	for (Rect* static_obj: static_objs) {
		if (obj->has_collision(static_obj)) {
			return true;
		}
	}
	return false;
}

void Game::check_vertically_static_collisions() noexcept {
	if (mario && !static_objs.empty() && mario->has_collision(static_objs.back())) {
		is_level_end_ = true;
	}
	
	for (Collisionable* obj: collisionable_objs) {
		for (Rect* static_obj: static_objs) {
			if (obj->has_collision(static_obj)) {
				obj->process_vertical_static_collision(static_obj);
				break;
			}
		}
	}
}

void Game::check_moving_platform_collisions() noexcept {
	for (PlatformRider* rider: platform_riders) {
		if (!rider->is_active()) {
			continue;
		}
		for (Collisionable* platform: moving_platforms) {
			const Rect bounds = rider->get_rect();
			if (platform->has_collision(&bounds)) {
				rider->process_moving_platform(platform);
			}
		}
	}
}

void Game::check_mushroom_collision() noexcept {
	if (!mario || !mario->is_active()) {
		return;
	}
	const auto now = std::chrono::steady_clock::now();
	for (Mushroom* mushroom: mushrooms) {
		if (!mushroom->is_active() || !mushroom->has_collision(mario)) {
			continue;
		}

		MushroomBonus bonus = mushroom->get_bonus();
		if (!bonus.poison) {
			Mario grown = *mario;
			grown.apply_mushroom_bonus(bonus, now);
			if (check_static_collisions(&grown)) {
				bonus.bonus_scale = 1;
			}
		}

		mario->apply_mushroom_bonus(bonus, now);
		mushroom->process_mario_collision(mario);
		remove_collisionable(mushroom);
		remove_platform_rider(mushroom);
		remove_movable(mushroom);
		remove_map_movable(mushroom);
	}
}

void Game::update_mushroom_bonus() noexcept {
	if (mario) {
		mario->update_mushroom_bonus(std::chrono::steady_clock::now());
	}
}

void Game::finish() noexcept {
	is_finished_ = true;
}

bool Game::is_finished() const noexcept {
	return is_finished_;
}

bool Game::is_level_end() const noexcept {
	return is_level_end_;
}

void Game::move_map_left(float step) noexcept {
	for (MapMovable* obj: map_movable_objs) {
		obj->move_map_left(step);
	}
}

void Game::move_map_right(float step) noexcept {
	for (MapMovable* obj: map_movable_objs) {
		obj->move_map_right(step);
	}
}

void Game::move_mario_horizontally(float offset) noexcept {
	if (!mario) {
		return;
	}
	constexpr float max_step = MapMovable::MAP_STEP;
	while (offset != 0) {
		const float step = std::max(-max_step, std::min(max_step, offset));
		Mario probe = *mario;
		probe.move_horizontal_offset(step);
		if (check_static_collisions(&probe)) {
			break;
		}
		if (step > 0) {
			move_map_left(step);
		} else {
			move_map_right(-step);
		}
		offset -= step;
	}
}

void Game::move_objs_horizontally() noexcept {
	for (Movable* obj: movable_objs) {
		obj->move_horizontally();
	}
}

void Game::move_objs_vertically() noexcept {
	for (Movable* obj: movable_objs) {
		obj->move_vertically();
	}
}

void Game::remove_collisionable(Collisionable* obj) {
	remove_obj(collisionable_objs, obj);
	remove_obj(moving_platforms, obj);
}

void Game::remove_map_movable(MapMovable* obj) {
	remove_obj(map_movable_objs, obj);
}

void Game::remove_mario() noexcept {
	mario = nullptr;
}

void Game::remove_movable(Movable* obj) {
	remove_obj(movable_objs, obj);
}

void Game::remove_objs() {
	collisionable_objs.clear();
	map_movable_objs.clear();
	movable_objs.clear();
	static_objs.clear();
	moving_platforms.clear();
	platform_riders.clear();
	mushrooms.clear();
	remove_mario();
}

void Game::remove_platform_rider(PlatformRider* rider) {
	remove_obj(platform_riders, rider);
}

void Game::remove_static_obj(Rect* obj) {
	remove_obj(static_objs, obj);
}

void Game::start_level() noexcept {
	is_level_end_ = false;
}

// ----------------------------------------------------------------------------
// 									PRIVATE
// ----------------------------------------------------------------------------
template<class T>
void Game::remove_obj(std::vector<T*>& container, T* obj) {
	container.erase(
		std::remove(
			container.begin(), container.end(), obj
		), 
		container.end()
	);
}
