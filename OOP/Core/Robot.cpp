#include "Robot.h"
#include "LevelUpper.h"
#include "SaveManager.h"

Robot::Robot(bool is_enemy, int max_hp, int max_energy, int attack, 
    int exp_to_up, int speed, int visible_tiles, bool is_dead)
        : is_enemy(is_enemy), max_hp(max_hp), max_energy(max_energy), attack(attack), exp_to_up(exp_to_up), 
        speed(speed), visible_tiles(visible_tiles), is_dead(is_dead) {
            this->hp = this->max_hp;
            this->energy = this->max_energy;
            this->exp = 0;
            this->waiting_level_up = 0;
            this->rank = 1;
            this->x = 0;
            this->y = 0;
    }

Robot::~Robot() {
    for (Abilities* ability : this->abilities) {
        delete ability;
    }
    for (Status* status : this->statuses) {
        delete status;
    }
}

int Robot::get_hp() {
    return this->hp;
}
int Robot::get_attack() {
    return this->attack;
}
int Robot::get_energy() {
    return this->energy;
}
int Robot::get_max_hp() {
    return this->max_hp;
}
int Robot::get_max_energy() {
    return this->max_energy;
}
bool Robot::get_is_enemy() {
    return this->is_enemy;
}
int Robot::get_speed() {
    int result = this->speed;
    for (Status* status : this->statuses) {
        result = status->modify_speed(result);
    }
    return result;
}
int Robot::get_exp() {
    return this->exp;
}
int Robot::get_exp_to_up() {
    return this->exp_to_up;
}
int Robot::get_visible_tiles() {
    return this->visible_tiles;
}
bool Robot::get_is_dead() {
    return this->is_dead;
}
int Robot::get_x() {
    return this->x;
}
int Robot::get_y() {
    return this->y;
}

void Robot::take_damage(int damage) {
	for (Status* status : this->statuses) {
		damage = status->absorb_damage(damage);
	}
	if (damage > 0) {
		set_hp(this->hp - damage);
	}
	remove_expired_statuses();
}

void Robot::take_exp(int exp) {
    if ((this->exp + exp) < this->exp_to_up) {
        this->exp += exp;
    } else {
        this->exp = (this->exp + exp) - this->exp_to_up;
        this->waiting_level_up += 1;
    }
}

void Robot::interaction_with_robots(Robot& other) {
    if (other.get_is_enemy() != this->is_enemy) {
        other.take_damage(do_damage());
    } else {
        this->heal(10);
        other.heal(10);
    }
}

void Robot::heal(int heal) {
    this->set_hp(this->hp + heal);
}

void Robot::regen_energy(int regen) {
    set_energy(this->energy + regen);
}

bool Robot::spend_energy(int amount) {
    int cur_energy = this->get_energy();
    if ((cur_energy - amount) >= 0) {
        set_energy(cur_energy - amount);
        return true;
    }
    return false;
}

void Robot::get_new_ability(Abilities* ability) {
    if (ability != nullptr) {
        this->abilities.push_back(ability);
    }
}

bool Robot::use_ability(int index, Tilemap& map, int target_x, int target_y) {
    if (index < 0 || index >= (int)this->abilities.size()) {
        return false;
    }
    for (Status* status : this->statuses) {
        if (status->blocks_ability()) {
            this->spend_energy(this->abilities[index]->get_cost());
            remove_expired_statuses();
            return false;
        }
    }
    return this->abilities[index]->use_ability(this, map, target_x, target_y);
}

int Robot::get_abilities_count() {
    return (int)this->abilities.size();
}

int Robot::get_statuses_count() {
    return (int)this->statuses.size();
}

std::string Robot::get_status_name(int index) {
    if (index < 0 || index >= (int)this->statuses.size()) {
        return "";
    }
    return this->statuses[index]->get_name();
}

Abilities* Robot::get_ability(int index) {
    return this->abilities[index];
}

int Robot::get_waiting_level_up() {
    return this->waiting_level_up;
}

void Robot::use_waiting_level_up() {
    if (this->waiting_level_up > 0) {
        this->waiting_level_up -= 1;
    }
}

bool Robot::has_ability(const std::string& name) {
    for (Abilities* ability : this->abilities) {
        if (ability->get_name() == name) {
            return true;
        }
    }
    return false;
}

void Robot::add_status(Status* status) {
    if (status == nullptr) {
        return;
    }
    for (Status* current : this->statuses) {
        if (current->get_name() == status->get_name()) {
            current->stack(*status);
            delete status;
            return;
        }
    }
    this->statuses.push_back(status);
    remove_expired_statuses();
}

void Robot::process_turn_end() {
    for (Status* status : this->statuses) {
        status->on_turn_end(this);
    }
    remove_expired_statuses();
}

void Robot::remove_expired_statuses() {
    for (int i = 0; i < (int)this->statuses.size(); i++) {
        if (this->statuses[i]->is_expired()) {
            delete this->statuses[i];
            this->statuses.erase(this->statuses.begin() + i);
            i -= 1;
        }
    }
}

bool Robot::can_use_any_ability() {
    for (Abilities* ability : this->abilities) {
        if (this->energy >= ability->get_cost()) {
            return true;
        }
    }
    return false;
}

void Robot::set_hp(int hp) {
    if (hp <= 0) { 
        this->hp = 0;
        this->is_dead = true;
        return;
    } else if (hp > this->max_hp) {
        this->hp = this->max_hp;
    } else {
        this->hp = hp;
    }
}

void Robot::set_energy(int energy) {
    if (energy < 0) {
        return;
    } else if (energy > this->max_energy) {
        this->energy = this->max_energy;
    } else {
        this->energy = energy;
    }
}

int Robot::do_damage() {
    return this->get_attack();
}

void Robot::set_position(int x, int y) {
    this->x = x;
    this->y = y;
}

int Robot::get_rank() {
    return this->rank;
}

void Robot::raise_rank() {
    this->rank += 1;
    this->max_hp += 10;
    this->max_energy += 20;
    this->exp_to_up += 50;
    this->attack += 10;
    this->speed += 1;
    set_hp(this->max_hp);
    set_energy(this->max_energy);
}

void Robot::reset_for_next_level() {
    this->energy = this->max_energy;
    for (Status* status : statuses) {
        delete status;
    }
    statuses.clear();
    this->is_dead = false;
}

bool Robot::is_valid() {
    if (max_hp <= 0 || max_energy < 0 || attack < 0 || speed < 0 || visible_tiles < 0) {
        return false;
    }
    if (hp < 0 || hp > max_hp || energy < 0 || energy > max_energy) {
        return false;
    }
    if (exp < 0 || exp_to_up <= 0 || waiting_level_up < 0 || rank < 1) {
        return false;
    }
    return (hp == 0) == is_dead;
}

nlohmann::json Robot::to_json() {
	SaveManager save_manager;
	nlohmann::json j;

	j["is_enemy"] = is_enemy;
	j["max_hp"] = max_hp;
	j["max_energy"] = max_energy;
	j["attack"] = attack;
	j["exp_to_up"] = exp_to_up;
	j["speed"] = speed;
	j["visible_tiles"] = visible_tiles;
	j["is_dead"] = is_dead;
	j["x"] = x;
	j["y"] = y;
	j["hp"] = hp;
	j["energy"] = energy;
	j["exp"] = exp;
	j["waiting_level_up"] = waiting_level_up;
	j["rank"] = rank;

	j["abilities"] = nlohmann::json::array();
	for (Abilities* ability : abilities) {
		j["abilities"].push_back(save_manager.save_ability(ability));
	}

	j["statuses"] = nlohmann::json::array();
	for (Status* status : statuses) {
		j["statuses"].push_back(save_manager.save_status(status));
	}
	return j;
}

bool Robot::from_json(const nlohmann::json& j) {
	SaveManager save_manager;
	try {
		is_enemy = j.at("is_enemy");
		max_hp = j.at("max_hp");
		max_energy = j.at("max_energy");
		attack = j.at("attack");
		exp_to_up = j.at("exp_to_up");
		speed = j.at("speed");
		visible_tiles = j.at("visible_tiles");
		is_dead = j.at("is_dead");
		hp = j.at("hp");
		energy = j.at("energy");
		exp = j.at("exp");
		waiting_level_up = j.at("waiting_level_up");
		rank = j.at("rank");
		x = j.at("x");
		y = j.at("y");

		if (is_valid() == false) {
			return false;
		}
		if (j.at("abilities").is_array() == false ||
			j.at("statuses").is_array() == false) {
			return false;
		}

		for (const nlohmann::json& aj : j.at("abilities")) {
			Abilities* ability = save_manager.load_ability(aj);

			if (ability == nullptr) {
				return false;
			}
			abilities.push_back(ability);
		}

		for (const nlohmann::json& sj : j.at("statuses")) {
			Status* status = save_manager.load_status(sj);

			if (status == nullptr) {
				return false;
			}
			statuses.push_back(status);
		}

	} catch (...) {
		return false;
	}
	return true;
}