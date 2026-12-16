#pragma once

#include "collectable.hpp"
#include "movable.hpp"
#include "platform_rider.hpp"
#include "rect_map_movable_adapter.hpp"

namespace sea {
	class RollingPickup : public RectMapMovableAdapter, public Movable, public PlatformRider, public Collectable {
		protected:
			RollingPickup(const Coord& top_left, int width, int height, Bonus bonus);

		public:
			Rect get_rect() const noexcept override;
			Speed get_speed() const noexcept override;

			void move_vertically() noexcept override;
			void process_moving_platform(Collisionable*) noexcept override;

			void process_horizontal_static_collision(Rect*) noexcept override;
			void process_mario_collision(Collisionable*) noexcept override;
			void process_vertical_static_collision(Rect*) noexcept override;
	};
}
