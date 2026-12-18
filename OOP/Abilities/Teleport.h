#ifndef TELEPORT_H
#define TELEPORT_H

#include "Abilities.h"

class Teleport : public Abilities {
private:
	int cost;
	int radius;

public:
	Teleport(int cost = 50, int radius = 5);

	bool use_ability(Robot* robot, Tilemap& map, int target_x, int target_y) override;
	std::string get_name() override;
	bool needs_target() override;
	void upgrade() override;
	int get_cost() override;
	int get_type_id() override;

	int get_radius();
};
#endif