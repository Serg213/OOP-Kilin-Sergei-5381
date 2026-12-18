#include "Teleport.h"
#include "Robot.h"
#include "Tilemap.h"

#include <cstdlib>

Teleport::Teleport(int cost, int radius)
	: cost(cost), radius(radius) {}

bool Teleport::use_ability(Robot* robot, Tilemap& map, int target_x, int target_y) {
	if (robot->get_energy() < cost) {
		return false;
	}
	if (std::abs(target_x - robot->get_x()) > radius || std::abs(target_y - robot->get_y()) > radius) {
		return false;
	}
	if (map.move_robot(robot, target_x, target_y) == false) {
		return false;
	}
	robot->spend_energy(cost);
	return true;
}

std::string Teleport::get_name() {
	return "Teleport";
}

bool Teleport::needs_target() {
	return true;
}

void Teleport::upgrade() {
	if (cost > 10) {
		cost -= 10;
	}
}

int Teleport::get_cost() {
	return cost;
}

int Teleport::get_type_id() {
	return 3;
}

int Teleport::get_radius() {
	return radius;
}