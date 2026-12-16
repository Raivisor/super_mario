#pragma once

#include "console_ui_obj_rect_adapter.hpp"
#include "mushroom.hpp"

namespace sea {
	class ConsoleMushroom : public Mushroom, public ConsoleUIObjectRectAdapter {
		public:
			ConsoleMushroom(const Coord& top_left, const int width, const int height, std::mt19937& gen);

			bool is_visible() const noexcept override;
			char get_brush() const noexcept override;
	};
}
