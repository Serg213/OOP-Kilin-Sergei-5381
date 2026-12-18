#include "Burn.h"
#include "Robot.h"

Burn::Burn(int turns, int damage)
	: turns(turns), damage(damage) {}

std::string Burn::get_name() {
	return "Burn";
}

void Burn::on_turn_end(Robot* robot) {
	if (turns > 0) {
		robot->take_damage(damage);
		turns -= 1;
	}
}

void Burn::stack(Status& other) {
	turns += static_cast<Burn&>(other).turns;
}

int Burn::absorb_damage(int damage) {
	return damage;
}

int Burn::modify_speed(int speed) {
	return speed;
}

bool Burn::blocks_ability() {
	return false;
}

bool Burn::is_expired() {
	return turns <= 0;
}

int Burn::get_type_id() {
	return 2;
}

int Burn::get_turns() {
	return turns;
}

int Burn::get_damage() {
	return damage;
}