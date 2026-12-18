#ifndef HIT_AROUND_H
#define HIT_AROUND_H

#include "Abilities.h"

class Hit_around : public Abilities {
private:
	int cost;
	int radius;

public:
	Hit_around(int cost = 50, int radius = 1);

	bool use_ability(Robot* robot, Tilemap& map, int target_x, int target_y) override;
	std::string get_name() override;
	bool needs_target() override;
	void upgrade() override;
	int get_cost() override;
	int get_type_id() override;

	int get_radius();
};
#endif