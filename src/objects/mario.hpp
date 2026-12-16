#pragma once

#include "platform_rider.hpp"
#include "movable.hpp"
#include "bonus.hpp"
#include "rect.hpp"
#include "speed.hpp"

#include <chrono>
#include <vector>

namespace sea {
	class Mario : public Movable, public PlatformRider {
		public:
			Mario(const Coord& top_left, const int width, const int height);

			Rect get_rect() const noexcept override;
			Speed get_speed() const noexcept override;
			float get_walk_step() const noexcept;
			
			void jump() noexcept;
			void move_map_left() noexcept;
			void move_map_right() noexcept;

			void move_vertically() noexcept override;

			void process_moving_platform(Collisionable*) noexcept override;

			void process_collectable_collision(const Bonus& bonus,
				std::chrono::steady_clock::time_point now, const std::vector<Rect*>& obstacles = {}) noexcept;
			void update_mushroom_bonus(std::chrono::steady_clock::time_point now) noexcept;

			void process_horizontal_static_collision(Rect*) noexcept override;
			void process_mario_collision(Collisionable*) noexcept override;
			void process_vertical_static_collision(Rect*) noexcept override;

		private:
			int original_width;
			int original_height;
			MushroomBonus mushroom_bonus;
			std::chrono::steady_clock::time_point mushroom_bonus_end{};
			bool mushroom_bonus_active = false;

			void resize(int new_width, int new_height) noexcept;
			void apply_mushroom_bonus(const MushroomBonus& bonus,
				std::chrono::steady_clock::time_point now, const std::vector<Rect*>& obstacles) noexcept;
	};
}
