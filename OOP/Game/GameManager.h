#ifndef GAME_MANAGER_H
#define GAME_MANAGER_H

#include <string>
#include <vector>

#include "Tilemap.h"
#include "Robot.h"
#include "LevelUpper.h"

class GameManager {
private:
	enum Phase {Normal, ChoosingAbility, LevelUp};

	Robot* player;
	Tilemap* tilemap;
	LevelUpper level_upper;

	Phase current_phase;
	int player_remaining_speed;
	bool waiting_target;
	int pending_ability;
	std::vector<std::string> current_levelup_options;

public:
	GameManager(Tilemap* tilemap, Robot* player);

	void start_player_turn();
	bool player_turn(const std::string& command);
	void enemies_turn();
	void regenerate_energy();
	void process_statuses();
	bool can_act();
	bool check_game_over();

	Robot* get_player();
	int get_remaining_speed();
	void set_remaining_speed(int speed);
	bool is_player_dead();
	bool all_enemies_dead();

	void handle_start_ability(const std::string& command);
	bool is_start_ability_chosen();
	bool is_choosing_ability();
	bool is_waiting_target();
	bool apply_target(int x, int y);
	void cancel_target();

	bool is_leveling_up();
	std::vector<std::string> get_level_up_options();
	void apply_level_up_choice(const std::string& command);

private:
	int get_choice(const std::string& command);
	void factories_turn();
	void remove_dead_enemies();
	void enemy_use_abilities(Robot* robot);
	bool teleport_near_player(Robot* robot, int index);
	bool has_waiting_level_up();
	bool use_ability_for_player(int index);
	bool cast_ability(int index, int target_x, int target_y);
};
#endif