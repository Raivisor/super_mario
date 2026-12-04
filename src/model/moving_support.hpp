#pragma once

#include "collisionable.hpp"
#include "rect.hpp"

#include <vector>

namespace sea {
	class MovingSupport : public virtual Rect {
		public:
			virtual void advance_support(Collisionable* player, std::vector<Rect*>& obtacles) noexcept = 0;
	};
}
