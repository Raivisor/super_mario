#pragma once

#include "mushroom_bonus.hpp"

#include <optional>

namespace sea {
	struct Bonus {
		int points = 0;
		std::optional<MushroomBonus> mushroom_effect;
	};
}
