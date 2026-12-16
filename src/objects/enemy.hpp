/**
	- Если создавать класс FlyableEenemy, JumpableEnemy и другие виды врагов, 
		то почему их нельзя наследовать от Enemy?
*/

#pragma once

#include "base_enemy.hpp"
#include "platform_rider.hpp"

namespace sea {
	class Enemy : public BaseEnemy, public PlatformRider {
		private:
			const Collisionable* riding_platform = nullptr;

		public:
			Enemy(const Coord& top_left, const int width, const int height);

			void move_horizontally() noexcept override;
			void move_vertically() noexcept override;
			void process_moving_platform(Collisionable* platform) noexcept override;
			void process_horizontal_static_collision(Rect*) noexcept override;
			void process_vertical_static_collision(Rect*) noexcept override;
	};
}
