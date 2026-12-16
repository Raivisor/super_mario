#pragma once

#include "rolling_pickup.hpp"

namespace sea {
	class Money : public RollingPickup {
		public:
			Money(const Coord& top_left, const int width, const int height);
	};
}
