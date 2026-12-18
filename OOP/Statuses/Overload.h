#ifndef OVERLOAD_H
#define OVERLOAD_H

#include "Status.h"

class Overload : public Status {
private:
	bool used;

public:
	Overload(bool used = false);

	std::string get_name() override;
	void on_turn_end(Robot* robot) override;
	void stack(Status& other) override;
	int absorb_damage(int damage) override;
	int modify_speed(int speed) override;
	bool blocks_ability() override;
	bool is_expired() override;
	int get_type_id() override;

	bool get_used();
};
#endif