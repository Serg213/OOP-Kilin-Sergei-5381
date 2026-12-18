#ifndef GAME_H
#define GAME_H

#include <string>
#include "Tilemap.h"
#include "Robot.h"
#include "GameManager.h"

template <typename GeneratorType>
class Game {
private:
	friend class SaveManager;
	GeneratorType generator;
	int current_level;
	int width;
	int height;

	Tilemap* tilemap;
	Robot* player;
	GameManager* manager;
	bool game_over;
	bool game_won;
	int mode;

	bool is_choosing_start_ability;
	bool is_choosing_target;

	bool start_level() {
		if (tilemap != nullptr && player != nullptr) {
			tilemap->get_tile(player->get_x(), player->get_y()).set_robot_on_tile(nullptr);
		}
		delete manager;
		manager = nullptr;

		delete tilemap;
		if (mode == 0) {
			width = 11 + (current_level - 1) * 2;
			height = width;
		}
		tilemap = new Tilemap(width, height);

		if (generator.generate(current_level, *tilemap) == false) {
			return false;
		}
		if (player == nullptr) {
			player = new Robot(false, 200, 100, 35, 100, 4, 4);
		} else {
			player->reset_for_next_level();
		}
		if (tilemap->spawn_player(player) == false) {
			return false;
		}
		manager = new GameManager(tilemap, player);

		return true;
	}

	bool advance_level() {
		current_level++;
		return start_level();
	}

	void finish_player_action(bool continue_turn) {
		if (manager->is_player_dead()) {
			game_over = true;
			return;
		}
		if (manager->is_leveling_up()) {
			return;
		}
		if (manager->all_enemies_dead()) {
			end_level();
			return;
		}
		if (continue_turn == false) {
			manager->enemies_turn();
			manager->regenerate_energy();
			manager->process_statuses();

			if (manager->is_player_dead()) {
				game_over = true;
				return;
			}
			if (manager->all_enemies_dead() &&
				manager->is_leveling_up() == false) {
				end_level();
				return;
			}
			manager->start_player_turn();
		}
	}

public:
	Game(const GeneratorType& gen, int mode, int width = 11, int height = 11)
		: generator(gen), current_level(1), width(width), height(height),
		  tilemap(nullptr), player(nullptr), manager(nullptr),
		  game_over(false), game_won(false), mode(mode),
		  is_choosing_start_ability(false), is_choosing_target(false) {}

	~Game() {
		delete manager;
		delete player;
		delete tilemap;
	}

	void start_new_game() {
		if (start_level()) {
			is_choosing_start_ability = true;
			manager->start_player_turn();
		} else {
			game_over = true;
		}
	}

	void execute_command(const std::string& command) {
		if (game_over || is_choosing_target) {
			return;
		}
		if (is_choosing_start_ability) {
			manager->handle_start_ability(command);

			if (manager->is_start_ability_chosen()) {
				is_choosing_start_ability = false;
			}
			return;
		}
		if (manager->is_leveling_up()) {
			manager->apply_level_up_choice(command);

			if (manager->is_leveling_up() == false) {
				finish_player_action(manager->can_act());
			}
			return;
		}
		bool continue_turn = manager->player_turn(command);

		if (manager->is_waiting_target()) {
			is_choosing_target = true;
			return;
		}
		finish_player_action(continue_turn);
	}

	void apply_target(int dx, int dy) {
		if (is_choosing_target == false) {
			return;
		}
		if (dx < -width || dx > width ||
			dy < -height || dy > height) {
			cancel_target();
			return;
		}
		int x = player->get_x() + dx;
		int y = player->get_y() - dy;

		manager->apply_target(x, y);
		is_choosing_target = false;
		finish_player_action(manager->can_act());
	}

	void cancel_target() {
		manager->cancel_target();
		is_choosing_target = false;
	}

	void end_level() {
		if (generator.has_next_level(current_level) == false) {
			game_won = true;
			game_over = true;
			return;
		}
		if (advance_level() == false) {
			game_over = true;
		} else {
			manager->start_player_turn();
		}
	}

	bool get_game_over() const {
		return game_over;
	}

	bool get_game_won() const {
		return game_won;
	}

	Robot* get_player() {
		return player;
	}

	Tilemap* get_tilemap() {
		return tilemap;
	}

	GameManager* get_manager() {
		return manager;
	}

	bool get_is_choosing_start_ability() const {
		return is_choosing_start_ability;
	}

	bool get_is_choosing_target() const {
		return is_choosing_target;
	}
};
#endif