#include "Visualizer.h"
#include <fstream>
#include <cstdlib>

template <bool Custom>
Visualizer<Custom>::Visualizer() {
	if (Custom) {
		load_from_file("visual.json");
	}
}

template <bool Custom>
void Visualizer<Custom>::load_from_file(const std::string& path) {
	std::ifstream file(path);

	if (!file) {
		draw_message("Visual config not found, using defaults");
		return;
	}
	try {
		nlohmann::json data;
		file >> data;
		for (const auto& view : data) {
			for (const auto& item : view) {
				std::string symbol = item.at("symbol");
				int color = item.at("color");

				if (symbol.size() != 1 || color < 0 || color > 255) {
					draw_message("Invalid visual config, using defaults");
					return;
				}
			}
		}
		settings = data;

	} catch (const nlohmann::json::exception&) {
		draw_message("Invalid visual config, using defaults");
	}
}

template <bool Custom>
void Visualizer<Custom>::draw_main_menu() {
	std::cout << "= MAIN MENU =\n";
	std::cout << "1 - New Game\n";
	std::cout << "2 - Load Game\n";
	std::cout << "3 - Exit\n";
}

template <bool Custom>
void Visualizer<Custom>::draw_mode_menu() {
	std::cout << "1 - Fixed levels\n";
	std::cout << "2 - Random levels\n";
	std::cout << "3 - Endless\n";
}

template <bool Custom>
void Visualizer<Custom>::draw_map(Tilemap& map, Robot* player) {
	int player_x = player->get_x();
	int player_y = player->get_y();
	int radius = player->get_visible_tiles();

	std::string view = get_mode_name();
	for (int y = 0; y < map.get_height(); y++) {
		for (int x = 0; x < map.get_width(); x++) {
			bool visible = std::abs(x - player_x) <= radius && std::abs(y - player_y) <= radius;

			Tile& tile = map.get_tile(x, y);
			char symbol = get_symbol_for_tile(tile, player, visible);
			std::string color = get_color_for_tile(tile, symbol, visible);

			std::string key(1, symbol);
			if (Custom && settings.contains(view) && settings[view].contains(key)) {
				std::string new_symbol = settings[view][key]["symbol"];
				int new_color = settings[view][key]["color"];

				symbol = new_symbol[0];
				color = "\033[38;5;" + std::to_string(new_color) + "m";
			}
			std::cout << color << " " << symbol << " ";
			if (color != "") {
				std::cout << "\033[0m";
			}
		}
		std::cout << std::endl;
	}
}

template <bool Custom>
void Visualizer<Custom>::draw_stats(Robot* player, int remaining_speed) {
	std::cout << "Rank: " << player->get_rank() << std::endl;
	std::cout << "HP: " << player->get_hp() << "/" << player->get_max_hp() << std::endl;
	std::cout << "Energy: " << player->get_energy() << "/" << player->get_max_energy() << std::endl;
	std::cout << "Exp: " << player->get_exp() << "/" << player->get_exp_to_up() << std::endl;
	std::cout << "Remaining speed: " << remaining_speed << std::endl;
	std::cout << "View: " << get_mode_name() << std::endl;
}

template <bool Custom>
void Visualizer<Custom>::draw_abilities(Robot* player) {
	for (int i = 0; i < player->get_abilities_count(); i++) {
		std::cout << i + 1 << " - " << player->get_ability(i)->get_name() << std::endl;
	}
}

template <bool Custom>
void Visualizer<Custom>::draw_start_choice() {
	std::cout << "Choose start ability:\n";
	std::cout << "1 - Hit_around\n";
	std::cout << "2 - Distant_hit\n";
	std::cout << "3 - Heal\n";
	std::cout << "4 - Teleport\n";
}

template <bool Custom>
void Visualizer<Custom>::draw_level_up_choice(const std::vector<std::string>& options) {
	std::cout << "Level up! Choose:" << std::endl;

	for (int i = 0; i < (int)options.size(); i++) {
		std::cout << i + 1 << " - " << options[i] << std::endl;
	}
}

template <bool Custom>
void Visualizer<Custom>::draw_player_statuses(Robot* player) {
	std::cout << "Statuses:";

	for (int i = 0; i < player->get_statuses_count(); i++) {
		std::cout << " " << player->get_status_name(i);
	}
	std::cout << std::endl;
}

template <bool Custom>
void Visualizer<Custom>::print_help(const std::vector<std::string>& lines) {
	std::cout << "Commands:" << std::endl;

	for (int i = 0; i < (int)lines.size(); i++) {
		std::cout << "  " << lines[i] << std::endl;
	}
}

template <bool Custom>
void Visualizer<Custom>::draw_message(const std::string& text) {
	std::cout << text << std::endl;
}

template <bool Custom>
void Visualizer<Custom>::next_mode() {
	mode = (mode + 1) % 4;
}

template <bool Custom>
std::string Visualizer<Custom>::get_mode_name() {
	if (mode == 1) {
		return "enemies";
	} else if (mode == 2) {
		return "impassable";
	} else if (mode == 3) {
		return "status tiles";
	}
	return "standard";
}

template <bool Custom>
std::string Visualizer<Custom>::get_color_for_tile(Tile& tile, char symbol, bool visible) {
	if (mode == 1 && symbol == 'e') {
		return "\033[31m";
	}
	if (mode == 2 && (symbol == '#' || symbol == 'F')) {
		return "\033[33m";
	}
	if (mode == 3 && visible && tile.get_statuses_count() > 0) {
		if (tile.get_statuses_count() >= 2) {
			return "\033[38;5;54m";
		}
		return "\033[38;5;213m";
	}
	return "";
}

template <bool Custom>
char Visualizer<Custom>::get_symbol_for_tile(Tile& tile, Robot* player, bool visible) {
	if (tile.get_is_discovered() == false) {
		return '?';
	}
	Robot* robot = tile.get_robot_on_tile();

	bool is_factory = tile.get_factory_on_tile() != nullptr;
	bool is_wall = tile.get_is_empty() == false && robot == nullptr && is_factory == false;

	if (visible == false) {
		if (is_wall) {
			return '#';
		}
		return '?';
	}
	if (robot != nullptr) {
		if (robot == player) {
			return 'p';
		}
		if (robot->get_is_enemy()) {
			return 'e';
		}
		return 'a';
	}
	if (is_factory) {
		return 'F';
	}
	if (is_wall) {
		return '#';
	}
	if (tile.get_passability() == 1) {
		return '1';
	}
	if (tile.get_passability() == 2) {
		return '2';
	}
	return '.';
}
template class Visualizer<true>;
template class Visualizer<false>;