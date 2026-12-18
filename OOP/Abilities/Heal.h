#ifndef HEAL_H
#define HEAL_H

#include "Abilities.h"

class Heal : public Abilities {
private:
	int cost;
	int heal_size;

public:
	Heal(int cost = 50, int heal_size = 50);

	bool use_ability(Robot* robot, Tilemap& map, int target_x, int target_y) override;
	std::string get_name() override;
	bool needs_target() override;
	void upgrade() override;
	int get_cost() override;
	int get_type_id() override;

	int get_heal_size();
};
#endif