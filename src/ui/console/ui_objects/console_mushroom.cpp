#include "console_mushroom.hpp"

using sea::ConsoleMushroom;

ConsoleMushroom::ConsoleMushroom(const Coord& top_left, const int width, const int height, std::mt19937& gen)
	: Mushroom(top_left, width, height, gen) {}

bool ConsoleMushroom::is_visible() const noexcept {
	return is_active();
}

char ConsoleMushroom::get_brush() const noexcept {
	return '^';
}
