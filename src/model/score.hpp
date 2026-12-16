#pragma once

#include "bonus.hpp"

namespace sea {
	struct Score {
		public:
			void apply_bonus(const Bonus& bonus) noexcept;
			void reset_points() noexcept;
			int get_points() const noexcept { return points; }

		private:
			int points = 0;
	};
}
