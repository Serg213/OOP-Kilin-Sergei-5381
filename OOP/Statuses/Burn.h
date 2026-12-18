#ifndef BURN_H
#define BURN_H

#include "Status.h"

class Burn : public Status {
private:
	int turns;
	int damage;

public:
	Burn(int turns = 3, int damage = 10);

	std::string get_name() override;
	void on_turn_end(Robot* robot) override;
	void stack(Status& other) override;
	int absorb_damage(int damage) override;
	int modify_speed(int speed) override;
	bool blocks_ability() override;
	bool is_expired() override;
	int get_type_id() override;

	int get_turns();
	int get_damage();
};
#endif