/**
	- Почему класс Rect наследуется виртуальным образом?

	- Что такое паттерн адаптер?
	- Для чего он применяется здесь?
	- Какую ещё роль выполняет этот класс?
*/

#pragma once

#include "map_movable.hpp"
#include "rect.hpp"

namespace sea {
	class RectMapMovableAdapter : virtual public Rect, public MapMovable {
		public:
			RectMapMovableAdapter(const Coord& top_left, const int width, const int height);
			
			void move_map_left(float step = MapMovable::MAP_STEP) noexcept override;
			void move_map_right(float step = MapMovable::MAP_STEP) noexcept override;
	};
}
