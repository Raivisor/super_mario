#pragma once

namespace sea {
	class MapMovable {
		public: 
			static const int MAP_STEP = 1;

		public:
			virtual void move_map_left(float step = MapMovable::MAP_STEP) noexcept = 0;
			virtual void move_map_right(float step = MapMovable::MAP_STEP) noexcept = 0;
	};
}
