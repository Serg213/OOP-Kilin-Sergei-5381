#include "Heal.h"
#include "Robot.h"
#include "Shield.h"

Heal::Heal(int cost, int heal_size)
	: cost(cost), heal_size(heal_size) {}

bool Heal::use_ability(Robot* robot, Tilemap& map, int target_x, int target_y) {
	if (robot->get_energy() < cost) {
		return false;
	}
	int excess = robot->get_hp() + heal_size - robot->get_max_hp();
	robot->heal(heal_size);
	if (excess > 0) {
		robot->add_status(new Shield(excess));
	}
	robot->spend_energy(cost);
	return true;
}

std::string Heal::get_name() {
	return "Heal";
}

bool Heal::needs_target() {
	return false;
}

void Heal::upgrade() {
	heal_size += 25;
}

int Heal::get_cost() {
	return cost;
}

int Heal::get_type_id() {
	return 2;
}

int Heal::get_heal_size() {
	return heal_size;
}