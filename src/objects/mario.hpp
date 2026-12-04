#pragma once

#include "collisionable.hpp"
#include "movable.hpp"
#include "rect.hpp"
#include "speed.hpp"

namespace sea {
	class Mario : public Movable, public Collisionable {
		private:
			bool on_platform = false;
			float platform_step = 0;

		public:
			Mario(const Coord& top_left, const int width, const int height);

			Rect get_rect() const noexcept override;
			Speed get_speed() const noexcept override;
			
			void move_map_left() noexcept;
			void move_map_right() noexcept;

			void move_vertically() noexcept override;
			void process_moving_platform(Collisionable* platform) noexcept override;

			void process_horizontal_static_collision(Rect*) noexcept override;
			void process_mario_collision(Collisionable*) noexcept override;
			void process_vertical_static_collision(Rect*) noexcept override;
	};
}
