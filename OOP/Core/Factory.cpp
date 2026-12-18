#include "Factory.h"
#include "Tilemap.h"

Factory::Factory(int spawn_cd, int x, int y) 
    : spawn_cd(spawn_cd), x(x), y(y) {
        this->cd_to_next_spawn = this->spawn_cd;
}

void Factory::iteration(Tilemap& map) {
    this->cd_to_next_spawn -= 1;
    if (this->cd_to_next_spawn <= 0) {
        spawn_enemy(map);
        this->cd_to_next_spawn = this->spawn_cd;
    }
}

int Factory::get_x() {
    return this->x;
}

int Factory::get_y() {
    return this->y;
}

void Factory::spawn_enemy(Tilemap& map) {
    map.spawn_enemy_near(this->x, this->y);
}

nlohmann::json Factory::to_json() const {
	nlohmann::json j;

	j["spawn_cd"] = spawn_cd;
	j["cd_to_next_spawn"] = cd_to_next_spawn;
	j["x"] = x;
	j["y"] = y;

	return j;
}

bool Factory::from_json(const nlohmann::json& j) {
	try {
		spawn_cd = j.at("spawn_cd");
		cd_to_next_spawn = j.at("cd_to_next_spawn");
		x = j.at("x");
		y = j.at("y");
	} catch (...) {
		return false;
	}
	return spawn_cd > 0 && cd_to_next_spawn > 0 && cd_to_next_spawn <= spawn_cd;
}