#ifndef VISUALIZER_H
#define VISUALIZER_H

#include <iostream>
#include <string>
#include <vector>
#include <nlohmann/json.hpp>
#include "Tilemap.h"
#include "Robot.h"

template <bool Custom>
class Visualizer {
private:
	int mode = 0;
	nlohmann::json settings;

	void load_from_file(const std::string& path);
	char get_symbol_for_tile(Tile& tile, Robot* player, bool visible);
	std::string get_color_for_tile(Tile& tile, char symbol, bool visible);

public:
	Visualizer();

	void draw_main_menu();
	void draw_mode_menu();
	void draw_map(Tilemap& map, Robot* player);
	void draw_stats(Robot* player, int remaining_speed);
	void draw_abilities(Robot* player);
	void draw_start_choice();
	void draw_level_up_choice(const std::vector<std::string>& options);
	void draw_player_statuses(Robot* player);
	void print_help(const std::vector<std::string>& lines);
	void draw_message(const std::string& text);

	void next_mode();
	std::string get_mode_name();
};
#endif