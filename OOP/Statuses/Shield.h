#ifndef SHIELD_H
#define SHIELD_H

#include "Status.h"

class Shield : public Status {
private:
	int amount;

public:
	Shield(int amount = 50);

	std::string get_name() override;
	void on_turn_end(Robot* robot) override;
	void stack(Status& other) override;
	int absorb_damage(int damage) override;
	int modify_speed(int speed) override;
	bool blocks_ability() override;
	bool is_expired() override;
	int get_type_id() override;

	int get_amount();
};
#endif