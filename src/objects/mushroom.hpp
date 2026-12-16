#pragma once

#include <random>

#include "rolling_pickup.hpp"

namespace sea {
	class Mushroom : public RollingPickup {
		public:
			Mushroom(const Coord& top_left, const int width, const int height, std::mt19937& gen);

		private:
			static MushroomBonus make_mushroom_bonus(std::mt19937& gen) noexcept;
	};
}
