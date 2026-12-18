#include "App.h"
#include "RandomLevelGenerator.h"
#include "FixedLevelGenerator.h"
#include "Game.h"

void App::run() {
	std::string warning = input.load_from_file("controls.cfg");

	if (warning != "") {
		visualizer.draw_message(warning);
	}
	while (running) {
		visualizer.draw_main_menu();

		std::string command = input.read_command();
		if (command == "choose_1") {
			visualizer.draw_mode_menu();

			command = input.read_command();
			if (command == "choose_1") {
				start_game(0, "");
			} else if (command == "choose_2") {
				start_game(1, "");
			} else if (command == "choose_3") {
				start_game(2, "");
			}
		} else if (command == "choose_2") {
			visualizer.draw_message("Enter file name:");

			std::string path = input.read_path();
			std::string error;
			int mode = saveManager.get_mode(path, error);
			if (mode != -1) {
				start_game(mode, path);
			} else {
				visualizer.draw_message(error);
			}
		} else if (command == "choose_3" || command == "quit") {
			running = false;
		}
	}
}

void App::start_game(int mode, const std::string& path) {
	if (mode == 0) {
		FixedLevelGenerator generator("levels/level_");
		Game<FixedLevelGenerator> game(generator, mode);
		play_game(game, path);

	} else if (mode == 1) {
		RandomLevelGenerator generator(5);
		Game<RandomLevelGenerator> game(generator, mode);
		play_game(game, path);

	} else if (mode == 2) {
		RandomLevelGenerator generator(0, true);
		Game<RandomLevelGenerator> game(generator, mode);
		play_game(game, path);
	}
}

template <class GameType>
void App::play_game(GameType& game, const std::string& path) {
	std::string error;

	if (path == "") {
		game.start_new_game();
	} else if (saveManager.load_game(path, game, error) == false) {
		visualizer.draw_message(error);
		return;
	}
	while (running && game.get_game_over() == false) {
		visualizer.draw_map(*game.get_tilemap(), game.get_player());
		visualizer.draw_stats(game.get_player(), game.get_manager()->get_remaining_speed());

		if (game.get_is_choosing_start_ability()) {
			visualizer.draw_start_choice();
		} else if (game.get_manager()->is_leveling_up()) {
			visualizer.draw_level_up_choice(game.get_manager()->get_level_up_options());
		} else if (game.get_manager()->is_choosing_ability()) {
			visualizer.draw_abilities(game.get_player());
		}
		std::string command = input.read_command();
		if (command == "menu") {
			return;

		} else if (command == "quit") {
			running = false;
			return;

		} else if (command == "switch_view") {
			visualizer.next_mode();

		} else if (command == "show_status") {
			visualizer.draw_player_statuses(game.get_player());

		} else if (command == "help") {
			visualizer.print_help(input.get_help_lines());

		} else if (command == "save") {
			visualizer.draw_message("Enter file name:");

			if (saveManager.save_game(input.read_path(), game, error) == false) {
				visualizer.draw_message(error);
			}
		} else if (command == "load") {
			visualizer.draw_message("Enter file name:");

			if (saveManager.load_game(input.read_path(), game, error) == false) {
				visualizer.draw_message(error);
			}
		} else if (command != "") {
			game.execute_command(command);

			if (game.get_game_over() == false && game.get_is_choosing_target()) {
				visualizer.draw_message("Enter dx and dy:");

				int dx, dy;
				if (input.read_coordinates(dx, dy)) {
					game.apply_target(dx, dy);
				} else {
					game.cancel_target();
				}
			}
		}
	}
	if (game.get_game_won()) {
		visualizer.draw_message("VICTORY!");
	} else {
		visualizer.draw_message("DEFEAT!");
	}
}