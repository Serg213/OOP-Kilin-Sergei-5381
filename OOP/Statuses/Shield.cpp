#include "Shield.h"

Shield::Shield(int amount)
	: amount(amount) {}

std::string Shield::get_name() {
	return "Shield";
}

void Shield::on_turn_end(Robot* robot) {}

void Shield::stack(Status& other) {
	amount += static_cast<Shield&>(other).amount;
}

int Shield::absorb_damage(int damage) {
	if (damage < amount) {
		amount -= damage;
		return 0;
	}
	damage -= amount;
	amount = 0;
	return damage;
}

int Shield::modify_speed(int speed) {
	return speed;
}

bool Shield::blocks_ability() {
	return false;
}

bool Shield::is_expired() {
	return amount <= 0;
}

int Shield::get_type_id() {
	return 3;
}

int Shield::get_amount() {
	return amount;
}