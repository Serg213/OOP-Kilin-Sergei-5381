#include "DistantHit.h"
#include "Robot.h"
#include "Tilemap.h"
#include "Burn.h"

#include <cstdlib>

Distant_hit::Distant_hit(int cost, int radius, int bonus_damage)
	: cost(cost), radius(radius), bonus_damage(bonus_damage) {}

bool Distant_hit::use_ability(Robot* robot, Tilemap& map, int target_x, int target_y) {
	if (robot->get_energy() < cost) {
		return false;
	}
	if (map.is_in_bounds(target_x, target_y) == false) {
		return false;
	}
	if (std::abs(target_x - robot->get_x()) > radius ||
		std::abs(target_y - robot->get_y()) > radius) {
		return false;
	}
	Robot* target = map.get_tile(target_x, target_y).get_robot_on_tile();
	if (target == nullptr || target == robot) {
		return false;
	}
	target->take_damage((robot->get_attack() + bonus_damage) * 3);
	target->add_status(new Burn());
	robot->spend_energy(cost);
	return true;
}

std::string Distant_hit::get_name() {
	return "Distant_hit";
}

bool Distant_hit::needs_target() {
	return true;
}

void Distant_hit::upgrade() {
	bonus_damage += 10;
}

int Distant_hit::get_cost() {
	return cost;
}

int Distant_hit::get_type_id() {
	return 1;
}

int Distant_hit::get_radius() {
	return radius;
}

int Distant_hit::get_bonus_damage() {
	return bonus_damage;
}