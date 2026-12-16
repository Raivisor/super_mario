#include "second_level.hpp"

#include "third_level.hpp"

using sea::SecondLevel;

SecondLevel::SecondLevel(UIFactory* ui_factory) : GameLevel(ui_factory) {
	init_data();
}

sea::GameLevel* SecondLevel::get_next() {
	if (!next) {
		clear_data();
		next = new sea::ThirdLevel(ui_factory);
	}
	return next;
}

// ----------------------------------------------------------------------------
// 									PROTECTED
// ----------------------------------------------------------------------------
void SecondLevel::init_data() {
	ui_factory->create_mario({39, 10}, 3, 3);

	ui_factory->create_ship({20, 25}, 55, 2);
	ui_factory->create_ship({90, 25}, 55, 2);
	ui_factory->create_full_box({28, 17}, 5, 2);
	ui_factory->create_box({52, 18}, 14, 2);
	ui_factory->create_box({78, 14}, 12, 2);
	ui_factory->create_full_box({94, 19}, 5, 2);
	ui_factory->create_box({106, 16}, 19, 2);
	ui_factory->create_full_box({116, 9}, 5, 2);
	ui_factory->create_box({137, 18}, 16, 2);
	ui_factory->create_enemy({62, 23}, 3, 2);
	ui_factory->create_flying_enemy({110, 22}, 3, 2, 15, 0.15f);
	ui_factory->create_enemy({132, 23}, 3, 2);

	ui_factory->create_ship({160, 25}, 55, 2);
	ui_factory->create_full_box({168, 17}, 6, 2);
	ui_factory->create_box({182, 15}, 12, 2);
	ui_factory->create_box({208, 17}, 12, 2);
	ui_factory->create_full_box({224, 18}, 8, 2);
	ui_factory->create_jumping_enemy({187, 23}, 3, 2);
	ui_factory->create_enemy({202, 23}, 3, 2);

	ui_factory->create_ship({230, 25}, 25, 2);
	ui_factory->create_moving_platform({258, 25}, 12, 2, 55, 0.4f);
	ui_factory->create_box({253, 17}, 9, 2);
	ui_factory->create_full_box({276, 15}, 8, 2);
	ui_factory->create_box({299, 17}, 8, 2);
	ui_factory->create_box({322, 16}, 9, 2);
	ui_factory->create_enemy({262, 23}, 3, 2);

	ui_factory->create_ship({328, 25}, 50, 2);
	ui_factory->create_full_box({340, 17}, 5, 2);
	ui_factory->create_box({357, 16}, 12, 2);
	ui_factory->create_full_box({375, 17}, 8, 2);
	ui_factory->create_flying_enemy({350, 22}, 3, 2, 12, 0.15f);
	ui_factory->create_jumping_enemy({371, 23}, 3, 2);

	ui_factory->create_ship({395, 20}, 30, 7);
}
