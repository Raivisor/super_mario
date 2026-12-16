#include "third_level.hpp"

using sea::ThirdLevel;

ThirdLevel::ThirdLevel(UIFactory* ui_factory) : GameLevel(ui_factory) {
	init_data();
}

sea::GameLevel* ThirdLevel::get_next() {
	return nullptr;
}

bool ThirdLevel::is_final() const noexcept {
	return true;
}

void ThirdLevel::init_data() {
	ui_factory->create_mario({39, 10}, 3, 3);

	ui_factory->create_ship({20, 25}, 38, 2);
	ui_factory->create_full_box({46, 19}, 7, 2);
	ui_factory->create_box({62, 16}, 10, 2);
	ui_factory->create_ship({80, 20}, 8, 7);
	ui_factory->create_box({87, 12}, 10, 2);
	ui_factory->create_box({105, 16}, 9, 2);
	ui_factory->create_ship({111, 25}, 7, 2);
	ui_factory->create_flying_enemy({77, 12}, 3, 2, 8, 0.18f);

	ui_factory->create_full_box({124, 18}, 9, 2);
	ui_factory->create_ship({142, 20}, 8, 7);
	ui_factory->create_box({154, 15}, 8, 2);
	ui_factory->create_full_box({166, 20}, 9, 2);
	ui_factory->create_ship({174, 25}, 7, 2);
	ui_factory->create_enemy({143, 18}, 3, 2);
	ui_factory->create_jumping_enemy({158, 13}, 3, 2);

	ui_factory->create_moving_platform({185, 23}, 8, 2, 10, 0.35f);
	ui_factory->create_box({184, 16}, 10, 2);
	ui_factory->create_ship({205, 20}, 10, 7);
	ui_factory->create_full_box({205, 12}, 10, 2);
	ui_factory->create_box({224, 16}, 10, 2);
	ui_factory->create_ship({240, 25}, 9, 2);
	ui_factory->create_full_box({245, 14}, 10, 2);
	ui_factory->create_enemy({209, 18}, 3, 2);
	ui_factory->create_enemy({242, 23}, 3, 2);
	ui_factory->create_flying_enemy({219, 11}, 3, 2, 17, 0.19f);

	ui_factory->create_box({259, 18}, 9, 2);
	ui_factory->create_ship({273, 20}, 9, 7);
	ui_factory->create_full_box({280, 13}, 9, 2);
	ui_factory->create_box({298, 16}, 10, 2);
	ui_factory->create_ship({307, 25}, 8, 2);
	ui_factory->create_full_box({321, 17}, 10, 2);
	ui_factory->create_jumping_enemy({278, 18}, 3, 2);
	ui_factory->create_enemy({310, 23}, 3, 2);
	ui_factory->create_flying_enemy({298, 11}, 3, 2, 17, 0.18f);

	ui_factory->create_ship({340, 20}, 16, 7);
}
