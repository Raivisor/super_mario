#pragma once

#include "collisionable.hpp"

namespace sea {
	class PlatformRider : public Collisionable {
		public:
			virtual void process_moving_platform(Collisionable*) noexcept = 0;
	};
}
