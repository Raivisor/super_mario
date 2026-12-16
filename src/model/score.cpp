#include "score.hpp"

using sea::Score;

void Score::apply_bonus(const Bonus& bonus) noexcept {
	points += bonus.points;
}

void Score::reset_points() noexcept {
	points = 0;
}
