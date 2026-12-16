#pragma once

#include "bonus.hpp"
#include "collectable.hpp"
#include "movable.hpp"
#include "mushroom_bonus.hpp"
#include "platform_rider.hpp"
#include "rect.hpp"
#include "rect_map_movable_adapter.hpp"
#include "speed.hpp"

#include <random>

namespace sea {
	class Mushroom : public RectMapMovableAdapter, public Movable, public PlatformRider, public Collectable {
		public:
			Mushroom(const Coord& top_left, const int width, const int height, std::mt19937& gen);

			Rect get_rect() const noexcept override;
			Speed get_speed() const noexcept override;

			void move_vertically() noexcept override;
			void process_moving_platform(Collisionable*) noexcept override;

			void process_horizontal_static_collision(Rect*) noexcept override;
			void process_mario_collision(Collisionable*) noexcept override;
			void process_vertical_static_collision(Rect*) noexcept override;

		private:
			MushroomBonus make_mushroom_bonus(std::mt19937& gen) noexcept;
	};
}
