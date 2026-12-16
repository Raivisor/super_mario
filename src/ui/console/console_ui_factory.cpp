#include "console_ui_factory.hpp"

using sea::ConsoleUIFactory;

ConsoleUIFactory::ConsoleUIFactory(Game* game) : UIFactory(game) {}

ConsoleUIFactory::~ConsoleUIFactory() {
	clear_data();
}

void ConsoleUIFactory::clear_data() {
	game->remove_objs();
	if (game_map) {
		game_map->remove_objs();
	}
	flying_enemies.clear();
	jumping_enemies.clear();
	moving_platforms.clear();
	mushrooms.clear();
	mario.reset();
	boxes.clear();
	full_boxes.clear();
	ships.clear();
	enemies.clear();
	moneys.clear();
}

void ConsoleUIFactory::create_box(
	const Coord& top_left, const int width, const int height
) {
	boxes.push_back(std::make_unique<ConsoleBox>(top_left, width, height));
	ConsoleBox* box = boxes.back().get();
	game->add_map_movable(box);
	game->add_static_obj(box);
	game_map->add_obj(box);
}

void ConsoleUIFactory::create_enemy(
	const Coord& top_left, const int width, const int height
) {
	enemies.push_back(std::make_unique<ConsoleEnemy>(top_left, width, height));
	ConsoleEnemy* enemy = enemies.back().get();
	game->add_map_movable(enemy);
	game->add_movable(enemy);
	game->add_collisionable(enemy);
	game->add_platform_rider(enemy);
	game_map->add_obj(enemy);
}

void ConsoleUIFactory::create_flying_enemy(
	const Coord& top_left, const int width, const int height,
	const float patrol_distance, const float speed
) {
	flying_enemies.emplace_back(new ConsoleFlyingEnemy(
		top_left, width, height, patrol_distance, speed));
	ConsoleFlyingEnemy* enemy = flying_enemies.back().get();
	game->add_map_movable(enemy);
	game->add_movable(enemy);
	game->add_collisionable(enemy);
	game_map->add_obj(enemy);
}

void ConsoleUIFactory::create_jumping_enemy(
	const Coord& top_left, const int width, const int height
) {
	jumping_enemies.emplace_back(new ConsoleJumpingEnemy(top_left, width, height));
	ConsoleJumpingEnemy* enemy = jumping_enemies.back().get();
	game->add_map_movable(enemy);
	game->add_movable(enemy);
	game->add_collisionable(enemy);
	game_map->add_obj(enemy);
}

void ConsoleUIFactory::create_full_box(
	const Coord& top_left, const int width, const int height
) {
	full_boxes.push_back(std::make_unique<ConsoleFullBox>(top_left, width, height, this));
	ConsoleFullBox* full_box = full_boxes.back().get();
	game->add_collisionable(full_box);
	game->add_map_movable(full_box);
	game->add_static_obj(full_box);
	game_map->add_obj(full_box);
}

void ConsoleUIFactory::create_mario(
	const Coord& top_left, const int width, const int height
) {
	auto next_mario = std::make_unique<ConsoleMario>(top_left, width, height);
	if (mario) {
		game->remove_collisionable(mario.get());
		game->remove_movable(mario.get());
		game->remove_platform_rider(mario.get());
		game->remove_mario();
		game_map->remove_obj(mario.get());
	}

	mario.swap(next_mario);
	game->add_collisionable(mario.get());
	game->add_movable(mario.get());
	game->add_mario(mario.get());
	game->add_platform_rider(mario.get());
	game_map->add_obj(mario.get());
}

void ConsoleUIFactory::create_money(
	const Coord& top_left, const int width, const int height
) {
	moneys.push_back(std::make_unique<ConsoleMoney>(top_left, width, height));
	ConsoleMoney* money = moneys.back().get();
	game->add_map_movable(money);
	game->add_movable(money);
	game->add_collisionable(money);
	game->add_platform_rider(money);
	game->add_collectable(money);
	game_map->add_obj(money);
}

void ConsoleUIFactory::create_moving_platform(
	const Coord& top_left, const int width, const int height,
	const float travel_distance, const float speed
) {
	moving_platforms.emplace_back(new ConsoleMovingPlatform(
		top_left, width, height, travel_distance, speed));
	ConsoleMovingPlatform* platform = moving_platforms.back().get();
	game->add_movable(platform);
	game->add_moving_platform(platform);
	game->add_map_movable(platform);
	game->add_static_obj(platform);
	game_map->add_obj(platform);
}

void ConsoleUIFactory::create_mushroom(
	const Coord& top_left, const int width, const int height
) {
	mushrooms.push_back(std::make_unique<ConsoleMushroom>(top_left, width, height, mushroom_rng));
	ConsoleMushroom* mushroom = mushrooms.back().get();
	game->add_map_movable(mushroom);
	game->add_movable(mushroom);
	game->add_collisionable(mushroom);
	game->add_platform_rider(mushroom);
	game->add_collectable(mushroom);
	game_map->add_obj(mushroom);
}

void ConsoleUIFactory::create_ship(
	const Coord& top_left, const int width, const int height
) {
	ships.push_back(std::make_unique<ConsoleShip>(top_left, width, height));
	ConsoleShip* ship = ships.back().get();
	game->add_map_movable(ship);
	game->add_static_obj(ship);
	game_map->add_obj(ship);
}

sea::GameMap* ConsoleUIFactory::get_game_map(const int height, const int width) {
	if (game_map == nullptr) {
		game_map = std::make_unique<ConsoleGameMap>(height, width);
	}
	return game_map.get();
}

sea::Mario* ConsoleUIFactory::get_mario() {
	return mario.get();
}
