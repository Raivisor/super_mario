#pragma once

#include "collisionable.hpp"

namespace sea {
	class PlatformRider : virtual public Collisionable {
		protected:
			float platform_step = 0;
			bool on_platform = false;

		public:
			virtual void process_moving_platform(Collisionable*) noexcept = 0;
	};
}
