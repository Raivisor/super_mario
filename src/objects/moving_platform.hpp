#pragma once

#include "collisionable.hpp"
#include "movable.hpp"
#include "ship.hpp"

namespace sea {
	class MovingPlatform : public Ship, public Movable, public Collisionable {
		private:
			const float travel_distance;
			float travelled_distance = 0;
			float last_step = 0;

		public:
			MovingPlatform(
				const Coord& top_left, const int width, const int height,
				const float travel_distance, const float speed = 0.2f
			);

			Rect get_rect() const noexcept override { return *this; }
			Speed get_speed() const noexcept override { return {0, last_step}; }
			bool has_collision(const Rect* obj) const noexcept override;

			void process_mario_collision(Collisionable*) noexcept override {}
			void process_horizontal_static_collision(Rect*) noexcept override {}
			void process_vertical_static_collision(Rect*) noexcept override {}

			void move_horizontally() noexcept override;
			void move_vertically() noexcept override {}
	};
}
