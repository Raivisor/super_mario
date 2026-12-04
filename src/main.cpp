/**
	Игровой цикл - это обощённое представление потока событий, происходящих в игре.

	Игровой цикл:
		1. Установка параметров игры
		2. Получение пользовательского ввода
		3. Обновление внутреннего состояния игры
		4. Обновление изображения на экране
		5. Проверка того, не окончена ли игра

		*** Если игра не окончена, то возвращаемся в пункт № 2.

		6. Завершение
		
	- Какие архитектурные принципы применены при реализации игры?
	
	- На основе какого приципа ООП построен алгоритм игры?
	- Какими элементами языка С++ реализуется этот принцип?
	- Приведите примеры кода, отображающие этот прицип.
*/
#include <chrono>
#include <thread>

#include "console_ui_factory.hpp"
#include "first_level.hpp"
#include "game.hpp"
#include "game_level.hpp"
#include "game_map.hpp"
#include "keyboard.hpp"
#include "mario.hpp"
#include "os_control_settings.hpp"
#include "ui_factory.hpp"

#ifdef WINDOWS_CONSOLE
	#include "windows_control_settings.hpp"
	#include "windows_keyboard.hpp"
#elif defined(LINUX_CONSOLE)
	#include "linux_control_settings.hpp"
	#include "linux_keyboard.hpp"
	#include "ncurses.h"
#endif

int main() {
	// 1. Установка параметров игры
	using namespace std::chrono_literals;
	
	const int map_height = 30;
	const int map_weight = 200;
	auto frame_delay = std::chrono::microseconds(0);
	
	sea::OSControlSettings* control_settings = nullptr;
	sea::KeyBoard* keyboard = nullptr;
	#ifdef WINDOWS_CONSOLE
		control_settings = new sea::WindowsControlSettings();
		keyboard = new sea::WindowsKeyBoard();
		frame_delay = std::chrono::microseconds(10000);
	#elif defined(LINUX_CONSOLE)
		control_settings = new sea::LinuxControlSettings(map_height, map_weight);
		keyboard = new sea::LinuxKeyboard();
		frame_delay = std::chrono::microseconds(33333);
	#endif
	
	control_settings->init();
	keyboard->off();
	keyboard->on();
	
	sea::Game game;
	sea::UIFactory* ui_factory = new sea::ConsoleUIFactory(&game);
	sea::GameMap* game_map = ui_factory->get_game_map(map_height, map_weight);
	sea::GameLevel* game_level = new sea::FirstLevel(ui_factory);
	sea::Mario* mario = ui_factory->get_mario();
	
	using Clock = std::chrono::steady_clock;
	bool paused = false;
	auto pause_until = Clock::time_point{};
	auto pause_level = [&]() {
		keyboard->off();
		keyboard->on();
		#ifdef LINUX_CONSOLE
			paused = true;
			pause_until = Clock::now() + 1000ms;
		#else
			std::this_thread::sleep_for(1000ms);
		#endif
	};

	sea::UserInput user_input;
	do {
		const auto frame_start = Clock::now();
		if (paused && frame_start >= pause_until) {
			paused = false;
			keyboard->off();
			keyboard->on();
		}
		// 2. Получение пользовательского ввода
		user_input = keyboard->get_user_input();
		if (user_input == sea::UserInput::EXIT) {
			game.finish();
		} else if (!paused) {
			switch (user_input) {
				case sea::UserInput::MAP_LEFT:
					mario->move_map_left();
					if (!game.check_static_collisions(mario)) {
						game.move_map_left();
					}
					mario->move_map_right();
					break;
				case sea::UserInput::MAP_RIGHT:
					mario->move_map_right();
					if (!game.check_static_collisions(mario)) {
						game.move_map_right();
					}
					mario->move_map_left();
					break;
				case sea::UserInput::MARIO_JUMP:
					mario->jump();
					break;
			}

			// 3. Обновление внутреннего состояния игры
			game.update_moving_platforms();
			game.move_objs_horizontally();
			game.check_horizontally_static_collisions();
			game.move_objs_vertically();
			game.check_mario_collision();
			game.check_vertically_static_collisions();
			ui_factory->remove_fallen_objects();

			if (game_map->is_below_map(mario->get_top()) || !mario->is_active()) {
				game_level->restart();
				mario = ui_factory->get_mario();
				game.start_level();
				pause_level();
			} else if (game.is_level_end()) {
				if (!game_level->is_final()) {
					game_level = game_level->get_next();
					mario = ui_factory->get_mario();
					game.start_level();
					pause_level();
				} else {
					game.finish();
				}
			}
		}

		// 4. Обновление изображения на экране
		game_map->refresh();
		control_settings->set_cursor_start_position();
		game_map->show();
		#ifdef LINUX_CONSOLE
			const auto elapsed = Clock::now() - frame_start;
			if (elapsed < frame_delay) {
				std::this_thread::sleep_for(frame_delay - elapsed);
			}
		#else
			std::this_thread::sleep_for(frame_delay);
		#endif
	} while (
		/* 5. Проверка того, не окончена ли игра */ 
		!game.is_finished()
	);
	
	// 6. Завершение
}
