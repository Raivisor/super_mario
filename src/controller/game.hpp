/**
	- Как объекты раскладываются по контейнерам?
*/

#pragma once

#include <vector>

#include "collectable.hpp"
#include "collisionable.hpp"
#include "map_movable.hpp"
#include "mario.hpp"
#include "movable.hpp"
#include "platform_rider.hpp"
#include "rect.hpp"
#include "score.hpp"

#include <chrono>

namespace sea {
	class Game {
		private:
			std::vector<MapMovable*> map_movable_objs;
			std::vector<Rect*> static_objs;
			std::vector<Collisionable*> collisionable_objs;
			std::vector<Movable*> movable_objs;
			std::vector<Collisionable*> moving_platforms;
			std::vector<PlatformRider*> platform_riders;
			std::vector<Collectable*> collectable_objs;
			
			Mario* mario = nullptr;
			
			Score score;

			bool is_finished_ = false;
			bool is_level_end_ = false;
			
		public:
			Game();
			
			void add_collisionable(Collisionable*);
			void add_map_movable(MapMovable*);
			void add_mario(Mario*);
			void add_movable(Movable*);
			void add_moving_platform(Collisionable*);
			void add_static_obj(Rect*);
			void add_platform_rider(PlatformRider*);
			void add_collectable(Collectable*);
			
			void check_horizontally_static_collisions() noexcept;
			void check_mario_collision();
			bool check_static_collisions(Collisionable* obj) const noexcept;
			void check_vertically_static_collisions() noexcept;
			void check_moving_platform_collisions() noexcept;
			void check_collectable_collision() noexcept;

			void update_mushroom_bonus() noexcept;

			int get_score() const noexcept;

			void finish() noexcept;
			
			bool is_finished() const noexcept;
			bool is_level_end() const noexcept;
			
			void move_map_left(float step = MapMovable::MAP_STEP) noexcept;
			void move_map_right(float step = MapMovable::MAP_STEP) noexcept;
			void move_mario_horizontally(float offset) noexcept;
			void move_objs_horizontally() noexcept;
			void move_objs_vertically() noexcept;
			
			void remove_collisionable(Collisionable*);
			void remove_map_movable(MapMovable*);
			void remove_mario() noexcept;
			void remove_movable(Movable*);
			void remove_objs();
			void remove_platform_rider(PlatformRider*);
			void remove_static_obj(Rect*);
			
			void start_level() noexcept;

		private:
			template<class T>
			void remove_obj(std::vector<T*>& container, T* obj);
	};
}
