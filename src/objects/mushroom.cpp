#include "mushroom.hpp"

using sea::Mushroom;

Mushroom::Mushroom(const Coord& top_left, const int width, const int height, std::mt19937& gen)
	: RollingPickup(top_left, width, height, Bonus{50, make_mushroom_bonus(gen)}) {}

sea::MushroomBonus Mushroom::make_mushroom_bonus(std::mt19937& gen) noexcept {
	sea::MushroomBonus bonus;
	bonus.poison = std::uniform_int_distribution<int>{1, 4}(gen) == 1;
	if (bonus.poison) {
		bonus.bonus_speed = std::uniform_real_distribution<float>{0.45f, 0.60f}(gen);
		bonus.bonus_jump = std::uniform_real_distribution<float>{0.65f, 0.85f}(gen);
	} else {
		bonus.bonus_scale = std::uniform_real_distribution<float>{1.25f, 1.65f}(gen);
		bonus.bonus_speed = std::uniform_real_distribution<float>{1.15f, 1.40f}(gen);
		bonus.bonus_jump = std::uniform_real_distribution<float>{1.05f, 1.20f}(gen);
	}
	return bonus;
}
