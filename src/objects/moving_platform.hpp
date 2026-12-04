#pragma once

#include "collisionable.hpp"
#include "moving_support.hpp"
#include "ship.hpp"

#include <vector>

namespace sea {
	class MovingPlatform : public Ship, public MovingSupport {
		private:
			const float travel_distance;
			float travelled_distance = 0;
			float speed;

		public:
			MovingPlatform(
				const Coord& top_left, const int width, const int height,
				const float travel_distance, const float speed = 0.2f
			);

			void move_horizontally() noexcept;

			void advance_support(Collisionable* player, std::vector<Rect*>& obtacles) noexcept override;
	};
}
