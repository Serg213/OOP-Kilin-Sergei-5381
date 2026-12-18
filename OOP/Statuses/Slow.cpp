#include "Slow.h"

Slow::Slow(int turns, bool fresh)
	: turns(turns), fresh(fresh) {}

std::string Slow::get_name() {
	return "Slow";
}

void Slow::on_turn_end(Robot* robot) {
	if (fresh) {
		fresh = false;
		return;
	}
	turns -= 1;
}

void Slow::stack(Status& other) {
	turns += static_cast<Slow&>(other).turns;
}

int Slow::absorb_damage(int damage) {
	return damage;
}

int Slow::modify_speed(int speed) {
	if (turns > 0) {
		return 0;
	}
	return speed;
}

bool Slow::blocks_ability() {
	return false;
}

bool Slow::is_expired() {
	return turns <= 0;
}

int Slow::get_type_id() {
	return 0;
}

int Slow::get_turns() {
	return turns;
}

bool Slow::get_fresh() {
	return fresh;
}