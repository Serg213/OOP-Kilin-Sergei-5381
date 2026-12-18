#ifndef DISTANT_HIT_H
#define DISTANT_HIT_H

#include "Abilities.h"

class Distant_hit : public Abilities {
private:
	int cost;
	int radius;
	int bonus_damage;

public:
	Distant_hit(int cost = 50, int radius = 3, int bonus_damage = 0);

	bool use_ability(Robot* robot, Tilemap& map, int target_x, int target_y) override;
	std::string get_name() override;
	bool needs_target() override;
	void upgrade() override;
	int get_cost() override;
	int get_type_id() override;

	int get_radius();
	int get_bonus_damage();
};
#endif