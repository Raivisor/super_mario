#include "game.hpp"

#include <algorithm>

using sea::Game;

namespace {
	bool overlaps_horizontally(const sea::Rect& a, const sea::Rect& b) noexcept {
		return a.get_right() > b.get_left() && a.get_left() < b.get_right();
	}

	float limit_platform_offset(const sea::Rect& rider, const sea::Rect& support,
		const std::vector<sea::Rect*>& obstacles, float dx) noexcept {
		const float left = rider.get_x();
		const float right = left + rider.get_width();
		const float top = rider.get_y();
		const float bottom = top + rider.get_height();
		for (const sea::Rect* obstacle: obstacles) {
			if (obstacle == &support || top >= obstacle->get_bottom()
				|| bottom <= obstacle->get_top()) {
				continue;
			}
			if (dx > 0 && obstacle->get_right() > left) {
				dx = std::min(dx, std::max(0.0f, obstacle->get_left() - right));
			} else if (dx < 0 && obstacle->get_left() < right) {
				dx = std::max(dx, std::min(0.0f, obstacle->get_right() - left));
			}
		}
		return dx;
	}
}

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

void Game::add_moving_platform(MovingPlatform* obj) {
	moving_platforms.push_back({obj, *obj, 0.0f});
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
				// TODO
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
		Movable* rider = obj->is_active() ? obj->platform_rider() : nullptr;
		const float vspeed = rider ? rider->get_vspeed() : 0.0f;
		const float bottom = rider ? rider->get_y() + rider->get_height() : 0.0f;
		for (Rect* static_obj: static_objs) {
			constexpr float rounding_margin = 0.5f;
			const float support_top = static_obj->get_top();
			if (rider && vspeed > 0 && bottom - vspeed <= support_top + rounding_margin
				&& bottom >= support_top && overlaps_horizontally(*rider, *static_obj)
				&& std::any_of(moving_platforms.begin(), moving_platforms.end(),
					[static_obj](const PlatformStep& step) { return step.platform == static_obj; })) {
				obj->process_platform_landing(static_obj);
				break;
			}
			if (obj->has_collision(static_obj)) {
				obj->process_vertical_static_collision(static_obj);
				break;
			}
		}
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

void Game::move_map_left() noexcept {
	for (MapMovable* obj: map_movable_objs) {
		obj->move_map_left();
	}
}

void Game::move_map_right() noexcept {
	for (MapMovable* obj: map_movable_objs) {
		obj->move_map_right();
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

void Game::update_moving_platforms() noexcept {
	for (PlatformStep& step: moving_platforms) {
		step.previous_bounds = *step.platform;
		step.platform->move_horizontally();
		step.dx = step.platform->get_x() - step.previous_bounds.get_x();
	}
	if (moving_platforms.empty()) {
		return;
	}

	for (Collisionable* obj: collisionable_objs) {
		const Movable* rider = obj->is_active() ? obj->platform_rider() : nullptr;
		if (!rider || rider->get_vspeed() != 0) {
			continue;
		}
		for (const PlatformStep& step: moving_platforms) {
			if (rider->get_bottom() == step.previous_bounds.get_top()
				&& overlaps_horizontally(*rider, step.previous_bounds)) {
				obj->process_platform_collision(
					limit_platform_offset(*rider, *step.platform, static_objs, step.dx));
				break;
			}
		}
	}
}

void Game::remove_collisionable(Collisionable* obj) {
	remove_obj(collisionable_objs, obj);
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
	remove_mario();
}

void Game::remove_static_obj(Rect* obj) {
	remove_obj(static_objs, obj);
	moving_platforms.erase(
		std::remove_if(moving_platforms.begin(), moving_platforms.end(),
			[obj](const PlatformStep& step) { return step.platform == obj; }),
		moving_platforms.end());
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
