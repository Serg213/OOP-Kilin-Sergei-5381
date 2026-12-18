#include "SaveManager.h"
#include <fstream>

#include "HitAround.h"
#include "DistantHit.h"
#include "Heal.h"
#include "Teleport.h"

#include "Slow.h"
#include "Overload.h"
#include "Burn.h"
#include "Shield.h"

bool SaveManager::save_to_file(const std::string& path, const nlohmann::json& j, std::string& error) {
	std::ofstream file(path);
	if (file.is_open() == false) {
		error = "Cannot open file";
		return false;
	}
	try {
		file << j.dump(4);
		file.close();
	} catch (...) {
		error = "Save error";
		return false;
	}
	if (file.fail()) {
		error = "Save error";
		return false;
	}
	return true;
}

bool SaveManager::load_from_file(const std::string& path, nlohmann::json& j, std::string& error) {
	std::ifstream file(path);
	if (file.is_open() == false) {
		error = "Cannot open file";
		return false;
	}
	try {
		file >> j;
	} catch (...) {
		error = "Invalid save file";
		return false;
	}
	return true;
}

int SaveManager::get_mode(const std::string& path, std::string& error) {
	nlohmann::json j;
	if (load_from_file(path, j, error) == false) {
		return -1;
	}
	if (j.contains("mode") &&
		(j["mode"] == 0 || j["mode"] == 1 || j["mode"] == 2)) {
		return j["mode"].get<int>();
	}
	error = "Invalid game mode";
	return -1;
}

nlohmann::json SaveManager::save_ability(Abilities* ability) {
	nlohmann::json j;

	int type = ability->get_type_id();
	j["type"] = type;
	j["cost"] = ability->get_cost();

	if (type == 0) {
		Hit_around* a = static_cast<Hit_around*>(ability);
		j["radius"] = a->get_radius();

	} else if (type == 1) {
		Distant_hit* a = static_cast<Distant_hit*>(ability);
		j["radius"] = a->get_radius();
		j["bonus_damage"] = a->get_bonus_damage();

	} else if (type == 2) {
		Heal* a = static_cast<Heal*>(ability);
		j["heal_size"] = a->get_heal_size();

	} else if (type == 3) {
		Teleport* a = static_cast<Teleport*>(ability);
		j["radius"] = a->get_radius();
	}
	return j;
}

Abilities* SaveManager::load_ability(const nlohmann::json& j) {
	int type = j.at("type");
	int cost = j.at("cost");

	if (cost <= 0) {
		return nullptr;
	}
	if (type == 0) {
		int radius = j.at("radius");
		if (radius <= 0) {
			return nullptr;
		}
		return new Hit_around(cost, radius);

	} else if (type == 1) {
		int radius = j.at("radius");
		int bonus_damage = j.at("bonus_damage");
		if (radius <= 0 || bonus_damage < 0) {
			return nullptr;
		}
		return new Distant_hit(cost, radius, bonus_damage);

	} else if (type == 2) {
		int heal_size = j.at("heal_size");
		if (heal_size <= 0) {
			return nullptr;
		}
		return new Heal(cost, heal_size);

	} else if (type == 3) {
		int radius = j.at("radius");
		if (radius <= 0) {
			return nullptr;
		}
		return new Teleport(cost, radius);
	}
	return nullptr;
}

nlohmann::json SaveManager::save_status(Status* status) {
	nlohmann::json j;
	int type = status->get_type_id();
	j["type"] = type;

	if (type == 0) {
		Slow* s = static_cast<Slow*>(status);
		j["turns"] = s->get_turns();
		j["fresh"] = s->get_fresh();

	} else if (type == 1) {
		Overload* s = static_cast<Overload*>(status);
		j["used"] = s->get_used();

	} else if (type == 2) {
		Burn* s = static_cast<Burn*>(status);
		j["turns"] = s->get_turns();
		j["damage"] = s->get_damage();

	} else if (type == 3) {
		Shield* s = static_cast<Shield*>(status);
		j["amount"] = s->get_amount();
	}
	return j;
}

Status* SaveManager::load_status(const nlohmann::json& j) {
	int type = j.at("type");
	Status* status = nullptr;

	if (type == 0) {
		int turns = j.at("turns");
		bool fresh = j.at("fresh");
		status = new Slow(turns, fresh);

	} else if (type == 1) {
		bool used = j.at("used");
		status = new Overload(used);

	} else if (type == 2) {
		int turns = j.at("turns");
		int damage = j.at("damage");
		if (damage < 0) {
			return nullptr;
		}
		status = new Burn(turns, damage);

	} else if (type == 3) {
		int amount = j.at("amount");
		status = new Shield(amount);
	}

	if (status != nullptr && status->is_expired()) {
		delete status;
		return nullptr;
	}
	return status;
}