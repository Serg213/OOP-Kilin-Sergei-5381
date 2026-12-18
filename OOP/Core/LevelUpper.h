#ifndef LEVEL_UPPER_H
#define LEVEL_UPPER_H

#include <string>
#include <vector>

class Abilities;
class Robot;

class LevelUpper {
private:
	std::vector<std::string> names = {
		"Hit_around",
		"Distant_hit",
		"Heal",
		"Teleport"
	};

public:
	bool is_waiting(Robot* player);
	std::vector<std::string> get_options(Robot* player);
	bool apply_choice(Robot* player, int choice);
	Abilities* create_ability(int id);

private:
	std::vector<int> get_missing_abilities(Robot* player);
};
#endif