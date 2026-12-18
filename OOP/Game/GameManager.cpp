#include <cstdlib>
#include <vector>

#include "Robot.h"
#include "Factory.h"
#include "GameManager.h"

GameManager::GameManager(Tilemap* tilemap, Robot* player) {
	this->tilemap = tilemap;
	this->player = player;
	this->player_remaining_speed = 0;
	this->current_phase = Normal;
	this->waiting_target = false;
	this->pending_ability = -1;
}

void GameManager::start_player_turn() {
	player_remaining_speed = player->get_speed();
}

bool GameManager::check_game_over() {
	return is_player_dead() || all_enemies_dead();
}

int GameManager::get_choice(const std::string& command) {
	if (command == "choose_1") {
		return 0;
	} else if (command == "choose_2") {
		return 1;
	} else if (command == "choose_3") {
		return 2;
	} else if (command == "choose_4") {
		return 3;
	}
	return -1;
}

bool GameManager::player_turn(const std::string& command) {
	if (current_phase == ChoosingAbility) {
		if (command == "confirm") {
			current_phase = Normal;
			return true;
		}
		int index = get_choice(command);
		if (index < 0 || index >= player->get_abilities_count()) {
			return true;
		}
		if (player->get_ability(index)->needs_target()) {
			pending_ability = index;
			waiting_target = true;
			return true;
		}
		if (use_ability_for_player(index)) {
			current_phase = Normal;
		}
		return can_act();
	}
	if (current_phase == LevelUp) {
		return true;
	}
	if (command == "confirm") {
		player_remaining_speed = 0;
		return false;
	}
	if (command == "use_ability") {
		if (player->get_abilities_count() > 0) {
			current_phase = ChoosingAbility;
		}
		return true;
	}
	int dx = 0, dy = 0;
	if (command == "move_up") {
		dy = -1;
	} else if (command == "move_down") {
		dy = 1;
	} else if (command == "move_left") {
		dx = -1;
	} else if (command == "move_right") {
		dx = 1;
	}

	if (dx == 0 && dy == 0) {
		return true;
	}
	if (player_remaining_speed <= 0) {
		return true;
	}
	int new_x = player->get_x() + dx;
	int new_y = player->get_y() + dy;

	if (tilemap->is_in_bounds(new_x, new_y) == false) {
		return true;
	}
	Robot* target = tilemap->get_tile(new_x, new_y).get_robot_on_tile();

	if (target != nullptr) {
		player->interaction_with_robots(*target);
		remove_dead_enemies();
		player_remaining_speed -= 1;

		return can_act();
	}
	if (tilemap->move_player_step(player, dx, dy, player_remaining_speed)) {
		tilemap->update_discovered(player);
	}
	return can_act();
}

bool GameManager::cast_ability(int index, int target_x, int target_y) {
	bool used = player->use_ability(index, *tilemap, target_x, target_y);

	if (used) {
		tilemap->update_discovered(player);
		remove_dead_enemies();
	}
	return used;
}

bool GameManager::use_ability_for_player(int index) {
	if (index < 0 || index >= player->get_abilities_count()) {
		return false;
	}
	return cast_ability(index, player->get_x(), player->get_y());
}

bool GameManager::is_waiting_target() {
	return this->waiting_target;
}

bool GameManager::apply_target(int x, int y) {
	if (waiting_target == false) {
		return false;
	}
	int index = pending_ability;
	waiting_target = false;
	pending_ability = -1;
	current_phase = Phase::Normal;

	if (tilemap->is_in_bounds(x, y) == false) {
		return false;
	}
	return cast_ability(index, x, y);
}

void GameManager::cancel_target() {
	waiting_target = false;
	pending_ability = -1;
	current_phase = Phase::Normal;
}

void GameManager::handle_start_ability(const std::string& command) {
	int choice = get_choice(command);

	if (choice >= 0) {
		player->get_new_ability(level_upper.create_ability(choice));
	}
}

bool GameManager::is_start_ability_chosen() {
	return player->get_abilities_count() > 0;
}

bool GameManager::is_choosing_ability() {
	return current_phase == Phase::ChoosingAbility;
}

bool GameManager::is_leveling_up() {
	if (has_waiting_level_up() && current_phase == Phase::Normal) {
		current_phase = Phase::LevelUp;
		current_levelup_options = level_upper.get_options(player);
	}
	return current_phase == Phase::LevelUp;
}

std::vector<std::string> GameManager::get_level_up_options() {
	return current_levelup_options;
}

void GameManager::apply_level_up_choice(const std::string& command) {
	int choice = get_choice(command);
	if (choice < 0 || choice >= (int)current_levelup_options.size()) {
		return;
	}
	level_upper.apply_choice(player, choice);
	current_levelup_options.clear();

	if (has_waiting_level_up() == false) {
		current_phase = Phase::Normal;
	} else {
		current_levelup_options = level_upper.get_options(player);
	}
}

void GameManager::enemies_turn() {
	for (Robot* robot : tilemap->get_robots()) {
		if (robot->get_is_dead()) {
			continue;
		}
		enemy_use_abilities(robot);
		int remaining_speed = robot->get_speed();

		while (remaining_speed > 0) {
			int dx = player->get_x() - robot->get_x();
			int dy = player->get_y() - robot->get_y();

			if (std::abs(dx) <= 1 && std::abs(dy) <= 1) {
				robot->interaction_with_robots(*player);
				break;
			}
			if (tilemap->move_robot_towards(robot, player->get_x(), player->get_y(), remaining_speed) == false) {
				break;
			}
		}
	}
	factories_turn();
}

void GameManager::regenerate_energy() {
	player->regen_energy(10);
	for (Robot* robot : tilemap->get_robots()) {
		if (robot->get_is_dead() == false) {
			robot->regen_energy(10);
		}
	}
}

Robot* GameManager::get_player() {
	return this->player;
}

int GameManager::get_remaining_speed() {
	return this->player_remaining_speed;
}

void GameManager::set_remaining_speed(int speed) {
	this->player_remaining_speed = speed;
}

bool GameManager::is_player_dead() {
	return player->get_is_dead();
}

bool GameManager::all_enemies_dead() {
	for (Robot* robot : tilemap->get_robots()) {
		if (robot->get_is_enemy() && robot->get_is_dead() == false) {
			return false;
		}
	}
	return true;
}

void GameManager::factories_turn() {
	for (Factory* factory : tilemap->get_factories()) {
		factory->iteration(*tilemap);
	}
}

void GameManager::remove_dead_enemies() {
	std::vector<Robot*> robots = tilemap->get_robots();

	for (Robot* robot : robots) {
		if (robot->get_is_dead()) {
			if (robot->get_is_enemy()) {
				player->take_exp(50);
			}
			tilemap->remove_robot(robot);
		}
	}
}

bool GameManager::teleport_near_player(Robot* robot, int index) {
	for (int dy = -1; dy <= 1; dy++) {
		for (int dx = -1; dx <= 1; dx++) {
			if (dx == 0 && dy == 0) {
				continue;
			}
			if (robot->use_ability(index, *tilemap, player->get_x() + dx, player->get_y() + dy)) {
				return true;
			}
		}
	}
	return false;
}

void GameManager::enemy_use_abilities(Robot* robot) {
	bool used = true;
	while (used) {
		used = false;
		for (int i = 0; i < robot->get_abilities_count(); i++) {
			if (robot->get_ability(i)->needs_target()) {
				int dx = player->get_x() - robot->get_x();
				int dy = player->get_y() - robot->get_y();

				if (std::abs(dx) <= 1 && std::abs(dy) <= 1) {
					continue;
				}
				if (teleport_near_player(robot, i)) {
					used = true;
				}

			} else if (robot->get_hp() < robot->get_max_hp()) {
				if (robot->use_ability(i, *tilemap, robot->get_x(), robot->get_y())) {
					used = true;
				}
			}
		}
	}
}

bool GameManager::can_act() {
	return player_remaining_speed > 0 || player->can_use_any_ability();
}

bool GameManager::has_waiting_level_up() {
	return level_upper.is_waiting(player);
}

void GameManager::process_statuses() {
	player->process_turn_end();

	for (Robot* robot : tilemap->get_robots()) {
		robot->process_turn_end();
	}
	remove_dead_enemies();
}