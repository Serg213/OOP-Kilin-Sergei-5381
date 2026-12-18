#include "Tile.h"

Tile::Tile(bool is_empty, bool is_discovered, int passability)
    : is_empty(is_empty), is_discovered(is_discovered), passability(passability), 
      robot_on_tile(nullptr), factory_on_tile(nullptr) {}

bool Tile::get_is_empty() {
    return this->is_empty;
}

bool Tile::get_is_discovered() {
    return this->is_discovered;
}

int Tile::get_passability() {
    return this->passability;
}

Robot* Tile::get_robot_on_tile() {
    return this->robot_on_tile;
}

Factory* Tile::get_factory_on_tile() {
    return this->factory_on_tile;
}

int Tile::get_statuses_count() {
    return (int)this->statuses.size();
}

int Tile::get_status_id(int index) {
    if (index < 0 || index >= (int)this->statuses.size()) {
        return -1;
    }
    return this->statuses[index];
}

void Tile::set_is_discovered(bool is_discovered) {
    this->is_discovered = is_discovered;
}

void Tile::set_robot_on_tile(Robot* robot) {
    if (robot == nullptr) {
        if (this->robot_on_tile == nullptr) {
            return;
        }
        this->robot_on_tile = nullptr;
        set_is_empty(true);
        return;
    }
    if (this->robot_on_tile != nullptr || this->is_empty == false) {
        return;
    }
    this->robot_on_tile = robot;
    set_is_empty(false);
}

void Tile::set_is_empty(bool is_empty) {
    this->is_empty = is_empty;
}

void Tile::set_passability(int passability) {
    if (passability < 0 || passability > 2) {
        return;
    }
    this->passability = passability;
}

void Tile::set_factory_on_tile(Factory* factory) {
    if ((factory == nullptr) || (this->factory_on_tile != nullptr) || (this->is_empty == false)) {
        return;
    }
    this->factory_on_tile = factory;
    set_is_empty(false);
}

void Tile::set_obstacle() {
    if (this->is_empty == false) {
        return;
    }
    set_is_empty(false);
}

void Tile::add_status_id(int id) {
    if (id < 0) {
        return;
    }
    this->statuses.push_back(id);
}

void Tile::remove_status_id(int index) {
    if (index < 0 || index >= (int)this->statuses.size()) {
        return;
    }
    this->statuses.erase(this->statuses.begin() + index);
}

nlohmann::json Tile::to_json() const {
	nlohmann::json j;

	j["is_obstacle"] = is_empty == false && robot_on_tile == nullptr && factory_on_tile == nullptr;
	j["is_discovered"] = is_discovered;
	j["passability"] = passability;
	j["statuses"] = statuses;

	return j;
}

bool Tile::from_json(const nlohmann::json& j) {
	try {
		bool obstacle = j.at("is_obstacle");
		int new_passability = j.at("passability");

		if (new_passability < 0 || new_passability > 2) {
			return false;
		}
		if (j.at("statuses").is_array() == false) {
			return false;
		}
		std::vector<int> new_statuses;
		for (const nlohmann::json& item : j.at("statuses")) {
			int id = item;

			if (id < 0) {
				return false;
			}
			new_statuses.push_back(id);
		}
		is_empty = (obstacle == false);
		is_discovered = j.at("is_discovered");
		passability = new_passability;
		statuses = new_statuses;
		robot_on_tile = nullptr;
		factory_on_tile = nullptr;

	} catch (...) {
		return false;
	}
	return true;
}