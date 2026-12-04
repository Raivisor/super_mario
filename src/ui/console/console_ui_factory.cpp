#include "console_ui_factory.hpp"

using sea::ConsoleUIFactory;

ConsoleUIFactory::ConsoleUIFactory(Game* game) : UIFactory(game) {}

void ConsoleUIFactory::clear_data() {
	game->remove_objs();
	game_map->remove_objs();
	flying_enemies.clear();
	jumping_enemies.clear();
	moving_platforms.clear();
	delete mario;
	mario = nullptr;
	boxes.clear();
	full_boxes.clear();
	ships.clear();
	enemies.clear();
	moneys.clear();
}

void ConsoleUIFactory::remove_fallen_objects() {
	auto remove_fallen = [this](auto& objects, const bool require_inactive) {
		for (auto it = objects.begin(); it != objects.end();) {
			auto* obj = it->get();
			if (game_map->is_below_map(obj->get_top())
				&& (!require_inactive || !obj->is_active())) {
				game->remove_collisionable(obj);
				game->remove_movable(obj);
				game->remove_map_movable(obj);
				game_map->remove_obj(obj);
				it = objects.erase(it);
			} else {
				++it;
			}
		}
	};
	remove_fallen(enemies, true);
	remove_fallen(flying_enemies, true);
	remove_fallen(jumping_enemies, true);
	remove_fallen(moneys, false);
}

void ConsoleUIFactory::create_box(
	const Coord& top_left, const int width, const int height
) {
	ConsoleBox* box = new ConsoleBox(top_left, width, height);
	boxes.emplace_back(box);
	game->add_map_movable(box);
	game->add_static_obj(box);
	game_map->add_obj(box);
}

void ConsoleUIFactory::create_enemy(
	const Coord& top_left, const int width, const int height
) {
	ConsoleEnemy* enemy = new ConsoleEnemy(top_left, width, height);
	enemies.emplace_back(enemy);
	game->add_map_movable(enemy);
	game->add_movable(enemy);
	game->add_collisionable(enemy);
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
	ConsoleFullBox* full_box = new ConsoleFullBox(top_left, width, height, this);
	full_boxes.emplace_back(full_box);
	game->add_collisionable(full_box);
	game->add_map_movable(full_box);
	game->add_static_obj(full_box);
	game_map->add_obj(full_box);
}

void ConsoleUIFactory::create_mario(
	const Coord& top_left, const int width, const int height
) {
	game->remove_collisionable(mario);
	game->remove_movable(mario);
	game->set_player(nullptr);
	game_map->remove_obj(mario);
	delete mario;
	mario = nullptr;
	
	mario = new ConsoleMario(top_left, width, height);
	game->add_collisionable(mario);
	game->add_movable(mario);
	game->set_player(mario);
	game_map->add_obj(mario);
}

void ConsoleUIFactory::create_money(
	const Coord& top_left, const int width, const int height
) {
	ConsoleMoney* money = new ConsoleMoney(top_left, width, height);
	moneys.emplace_back(money);
	game->add_map_movable(money);
	game->add_movable(money);
	game->add_collisionable(money);
	game_map->add_obj(money);
}

void ConsoleUIFactory::create_ship(
	const Coord& top_left, const int width, const int height
) {
	ConsoleShip* ship = new ConsoleShip(top_left, width, height);
	ships.emplace_back(ship);
	game->add_map_movable(ship);
	game->add_static_obj(ship);
	game_map->add_obj(ship);
}

void ConsoleUIFactory::create_moving_platform(
	const Coord& top_left, const int width, const int height,
	const float travel_distance, const float speed
) {
	moving_platforms.emplace_back(new ConsoleMovingPlatform(
		top_left, width, height, travel_distance, speed));
	ConsoleMovingPlatform* platform = moving_platforms.back().get();
	game->add_moving_support(platform);
	game->add_map_movable(platform);
	game->add_static_obj(platform);
	game_map->add_obj(platform);
}

sea::GameMap* ConsoleUIFactory::get_game_map(const int height, const int width) {
	if (game_map == nullptr) {
		game_map = new ConsoleGameMap(height, width);
	}
	return game_map;
}

sea::Mario* ConsoleUIFactory::get_mario() {
	return mario;
}
