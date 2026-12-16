#include "money.hpp"

using sea::Money;

Money::Money(const Coord& top_left, const int width, const int height)
	: RollingPickup(top_left, width, height, Bonus{100, std::nullopt}) {}
