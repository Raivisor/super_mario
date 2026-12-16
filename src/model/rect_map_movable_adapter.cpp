#include "rect_map_movable_adapter.hpp"

using sea::RectMapMovableAdapter;

RectMapMovableAdapter::RectMapMovableAdapter(
	const Coord& top_left, const int width, const int height) {
	this->top_left = top_left;
	this->width = width;
	this->height = height;
}

void RectMapMovableAdapter::move_map_left(float step) noexcept {
	top_left.x -= step;
}

void RectMapMovableAdapter::move_map_right(float step) noexcept {
	top_left.x += step;
}
