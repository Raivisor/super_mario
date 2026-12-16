#pragma once

#include "bonus.hpp"
#include "collisionable.hpp"

namespace sea {
	class Collectable : virtual public Collisionable {
		private:
			Bonus bonus;

		protected:
			explicit Collectable(Bonus value) noexcept : bonus(value) {}

		public:
			Bonus get_bonus() const noexcept { return bonus; }
	};
}
