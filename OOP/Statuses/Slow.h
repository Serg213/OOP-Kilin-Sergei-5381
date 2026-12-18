#ifndef SLOW_H
#define SLOW_H

#include "Status.h"

class Slow : public Status {
private:
	int turns;
	bool fresh;

public:
	Slow(int turns = 1, bool fresh = true);

	std::string get_name() override;
	void on_turn_end(Robot* robot) override;
	void stack(Status& other) override;
	int absorb_damage(int damage) override;
	int modify_speed(int speed) override;
	bool blocks_ability() override;
	bool is_expired() override;
	int get_type_id() override;

	int get_turns();
	bool get_fresh();
};
#endif