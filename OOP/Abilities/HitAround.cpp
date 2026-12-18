#include "HitAround.h"
#include "Robot.h"
#include "Tilemap.h"
#include "Overload.h"

Hit_around::Hit_around(int cost, int radius)
	: cost(cost), radius(radius) {}

bool Hit_around::use_ability(Robot* robot, Tilemap& map, int target_x, int target_y) {
	if (robot->get_energy() < cost) {
		return false;
	}
	for (int y = robot->get_y() - radius; y <= robot->get_y() + radius; y++) {
		for (int x = robot->get_x() - radius; x <= robot->get_x() + radius; x++) {
			if (map.is_in_bounds(x, y) == false) {
				continue;
			}
			Robot* target = map.get_tile(x, y).get_robot_on_tile();
			if (target != nullptr && target != robot) {
				target->take_damage(robot->get_attack() * 2);
				target->add_status(new Overload());
			}
		}
	}
	robot->spend_energy(cost);
	return true;
}

std::string Hit_around::get_name() {
	return "Hit_around";
}

bool Hit_around::needs_target() {
	return false;
}

void Hit_around::upgrade() {
	radius += 1;
}

int Hit_around::get_cost() {
	return cost;
}

int Hit_around::get_type_id() {
	return 0;
}

int Hit_around::get_radius() {
	return radius;
}