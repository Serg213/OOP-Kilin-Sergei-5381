#include "Overload.h"

Overload::Overload(bool used)
	: used(used) {}

std::string Overload::get_name() {
	return "Overload";
}

void Overload::on_turn_end(Robot* robot) {}

void Overload::stack(Status& other) {}

int Overload::absorb_damage(int damage) {
	return damage;
}

int Overload::modify_speed(int speed) {
	return speed;
}

bool Overload::blocks_ability() {
	if (used) {
		return false;
	}
	used = true;
	return true;
}

bool Overload::is_expired() {
	return used;
}

int Overload::get_type_id() {
	return 1;
}

bool Overload::get_used() {
	return used;
}