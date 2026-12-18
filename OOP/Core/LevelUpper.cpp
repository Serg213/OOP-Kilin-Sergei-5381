#include "LevelUpper.h"
#include "Robot.h"
#include "HitAround.h"
#include "DistantHit.h"
#include "Heal.h"
#include "Teleport.h"

Abilities* LevelUpper::create_ability(int id) {
	if (id == 0) {
		return new Hit_around();
	} else if (id == 1) {
		return new Distant_hit();
	} else if (id == 2) {
		return new Heal();
	} else if (id == 3) {
		return new Teleport();
	}
	return nullptr;
}

bool LevelUpper::is_waiting(Robot* player) {
	return player->get_waiting_level_up() > 0;
}

std::vector<int> LevelUpper::get_missing_abilities(Robot* player) {
	std::vector<int> missing;

	for (int id = 0; id < (int)this->names.size(); id++) {
		if (player->has_ability(this->names[id]) == false) {
			missing.push_back(id);
		}
	}
	return missing;
}

std::vector<std::string> LevelUpper::get_options(Robot* player) {
	std::vector<std::string> options;

	for (int i = 0; i < player->get_abilities_count(); i++) {
		options.push_back("Upgrade " + player->get_ability(i)->get_name());
	}
	for (int id : get_missing_abilities(player)) {
		options.push_back("New " + this->names[id]);
	}
	return options;
}

bool LevelUpper::apply_choice(Robot* player, int choice) {
	int owned = player->get_abilities_count();
	std::vector<int> missing = get_missing_abilities(player);

	if (choice < 0 || choice >= owned + (int)missing.size()) {
		return false;
	}
	if (choice < owned) {
		player->get_ability(choice)->upgrade();
	} else {
		player->get_new_ability(create_ability(missing[choice - owned]));
	}

	player->raise_rank();
	player->use_waiting_level_up();
	return true;
}