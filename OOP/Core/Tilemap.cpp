#include "Tilemap.h"
#include "Tile.h"
#include "Robot.h"
#include "Factory.h"

#include "Heal.h"
#include "Teleport.h"

#include "Status.h"
#include "Slow.h"
#include "Overload.h"
#include "Burn.h"
#include "Shield.h"

#include <cstdlib>

Tilemap::Tilemap(int width, int height)
    : width(width), height(height) {
    check_bounds();
    this->tilemap.resize(this->height, std::vector<Tile>(this->width));
}

Tilemap::~Tilemap() {
    for (Robot* robot : robots) {
        delete robot;
    }
    for (Factory* factory : factories) {
        delete factory;
    }
}

bool Tilemap::is_in_bounds(int x, int y) {
    if (x < 0 || y < 0 || x > width - 1 || y > height - 1) {
        return false;
    }
    return true;
}

int Tilemap::get_width() {
    return this->width;
}

int Tilemap::get_height() {
    return this->height;
}

Tile& Tilemap::get_tile(int x, int y) {
    return this->tilemap[y][x];
}

std::vector<Factory*>& Tilemap::get_factories() {
    return this->factories;
}

std::vector<Robot*>& Tilemap::get_robots() {
    return this->robots;
}

bool Tilemap::spawn_player(Robot* player) {
    int x = width / 2;
    int y = height / 2;
    if (get_tile(x, y).get_is_empty() == false) {
        return false;
    }
    place_robot(player, x, y);
    update_discovered(player);
    return true;
}

void Tilemap::spawn_enemy_near(int x, int y) {
    for (int j = y - 1; j <= y + 2; j++) {
        for (int i = x - 1; i <= x + 2; i++) {
            if (is_in_bounds(i, j) == false || get_tile(i, j).get_is_empty() == false) {
                continue;
            }
            Robot* enemy = create_robot(true);
            place_robot(enemy, i, j);
            this->robots.push_back(enemy);
            return;
        }
    }
}

bool Tilemap::move_robot(Robot* robot, int new_x, int new_y) {
    if (is_in_bounds(new_x, new_y) == false || get_tile(new_x, new_y).get_is_empty() == false) {
        return false;
    }
    get_tile(robot->get_x(), robot->get_y()).set_robot_on_tile(nullptr);
    place_robot(robot, new_x, new_y);
    apply_tile_statuses(robot, new_x, new_y);
    return true;
}

void Tilemap::remove_robot(Robot* robot) {
    get_tile(robot->get_x(), robot->get_y()).set_robot_on_tile(nullptr);
    for (int i = 0; i < (int)robots.size(); i++) {
        if (robots[i] == robot) {
            robots.erase(robots.begin() + i);
            break;
        }
    }
    delete robot;
}

bool Tilemap::move_player_step(Robot* player, int dx, int dy, int& remaining_speed) {
    return this->movement.move_player(*this, player, dx, dy, remaining_speed);
}

bool Tilemap::move_robot_towards(Robot* robot, int target_x, int target_y, int& remaining_speed) {
    return this->movement.move_robot_towards(*this, robot, target_x, target_y, remaining_speed);
}

void Tilemap::update_discovered(Robot* player) {
    int radius = player->get_visible_tiles();
    for (int y = player->get_y() - radius; y <= player->get_y() + radius; y++) {
        for (int x = player->get_x() - radius; x <= player->get_x() + radius; x++) {
            if (is_in_bounds(x, y) == false) {
                continue;
            }
            get_tile(x, y).set_is_discovered(true);
        }
    }
}

void Tilemap::set_width(int width) {
    this->width = width;
}

void Tilemap::set_height(int height) {
    this->height = height;
}

void Tilemap::check_bounds() {
    if (get_width() < 7) {
        set_width(7);
    } else if (get_width() > 30) {
        set_width(30);
    }
    if (get_height() < 7) {
        set_height(7);
    } else if (get_height() > 30) {
        set_height(30);
    }
}

void Tilemap::place_robot(Robot* robot, int x, int y) {
    get_tile(x, y).set_robot_on_tile(robot);
    robot->set_position(x, y);
}

Status* Tilemap::create_status(int id) {
    if (id == 0) {
        return new Slow();
    } else if (id == 1) {
        return new Overload();
    } else if (id == 2) {
        return new Burn();
    } else if (id == 3) {
        return new Shield();
    }
    return nullptr;
}

void Tilemap::apply_tile_statuses(Robot* robot, int x, int y) {
    Tile& tile = get_tile(x, y);
    int count = tile.get_statuses_count();
    if (count == 0) {
        return;
    }
    for (int i = 0; i < count; i++) {
        Status* status = create_status(tile.get_status_id(i));
        if (status != nullptr) {
            robot->add_status(status);
        }
    }
    std::uniform_int_distribution<int> pick(0, count - 1);
    tile.remove_status_id(pick(this->rng));
}

void Tilemap::set_tile_obstacle(int x, int y) {
    if (is_in_bounds(x, y) == false) {
        return;
    }
    get_tile(x, y).set_obstacle();
}

void Tilemap::set_tile_passability(int x, int y, int value) {
    if (is_in_bounds(x, y) == false) {
        return;
    }
    get_tile(x, y).set_passability(value);
}

void Tilemap::set_tile_statuses(int x, int y, int status1, int status2) {
    if (is_in_bounds(x, y) == false) {
        return;
    }
    if (status1 >= 0) {
        get_tile(x, y).add_status_id(status1);
    }
    if (status2 >= 0) {
        get_tile(x, y).add_status_id(status2);
    }
}

void Tilemap::spawn_robot_at(int x, int y, bool is_enemy) {
    if (is_in_bounds(x, y) == false) {
        return;
    }
    if (get_tile(x, y).get_is_empty() == false) {
        return;
    }
    Robot* robot = create_robot(is_enemy);
    place_robot(robot, x, y);
    this->robots.push_back(robot);
}

Robot* Tilemap::create_robot(bool is_enemy) {
    Robot* robot = new Robot(is_enemy);
    if (is_enemy) {
        for (int i = 1; i < enemy_rank; i++) {
            robot->raise_rank();
        }
    }
    std::uniform_int_distribution<int> dist(0, 1);
    if (dist(rng) == 0) {
        robot->get_new_ability(new Heal());
    } else {
        robot->get_new_ability(new Teleport());
    }
    return robot;
}

bool Tilemap::spawn_factory_at(int x, int y, int cd) {
    for (int dy = 0; dy < 2; dy++) {
        for (int dx = 0; dx < 2; dx++) {
            if (is_in_bounds(x + dx, y + dy) == false || get_tile(x + dx, y + dy).get_is_empty() == false) {
                return false;
            }
        }
    }
    Factory* factory = new Factory(cd, x, y);
    for (int dy = 0; dy < 2; dy++) {
        for (int dx = 0; dx < 2; dx++) {
            get_tile(x + dx, y + dy).set_factory_on_tile(factory);
        }
    }
    this->factories.push_back(factory);
    return true;
}

void Tilemap::set_enemy_rank(int rank) {
    if (rank >= 1) {
        this->enemy_rank = rank;
    }
}

int Tilemap::get_status_count() {
    return 4;
}

bool Tilemap::put_on_tile(Robot* robot) {
    if (is_in_bounds(robot->get_x(), robot->get_y()) == false) {
        return false;
    }
    Tile& tile = get_tile(robot->get_x(), robot->get_y());
    tile.set_robot_on_tile(robot);
    return tile.get_robot_on_tile() == robot;
}

bool Tilemap::restore_player(Robot* player) {
    return put_on_tile(player);
}

bool Tilemap::restore_robot(Robot* robot) {
    if (put_on_tile(robot) == false) {
        return false;
    }
    robots.push_back(robot);
    return true;
}

bool Tilemap::restore_factory(Factory* factory) {
    for (int dy = 0; dy < 2; dy++) {
        for (int dx = 0; dx < 2; dx++) {
            int x = factory->get_x() + dx;
            int y = factory->get_y() + dy;
            if (is_in_bounds(x, y) == false || get_tile(x, y).get_is_empty() == false) {
                return false;
            }
        }
    }
    for (int dy = 0; dy < 2; dy++) {
        for (int dx = 0; dx < 2; dx++) {
            get_tile(factory->get_x() + dx, factory->get_y() + dy).set_factory_on_tile(factory);
        }
    }
    factories.push_back(factory);
    return true;
}

nlohmann::json Tilemap::to_json() {
	nlohmann::json j;

	j["width"] = width;
	j["height"] = height;
	j["enemy_rank"] = enemy_rank;
	j["tiles"] = nlohmann::json::array();

	for (int y = 0; y < height; y++) {
		nlohmann::json row = nlohmann::json::array();
		for (int x = 0; x < width; x++) {
			row.push_back(tilemap[y][x].to_json());
		}
		j["tiles"].push_back(row);
	}
	j["factories"] = nlohmann::json::array();
	for (Factory* factory : factories) {
		j["factories"].push_back(factory->to_json());
	}

	j["robots"] = nlohmann::json::array();
	for (Robot* robot : robots) {
		j["robots"].push_back(robot->to_json());
	}
	return j;
}

bool Tilemap::from_json(const nlohmann::json& j) {
	try {
		if (j.at("width") != width || j.at("height") != height) {
			return false;
		}
		int rank = j.at("enemy_rank");
		if (rank < 1) {
			return false;
		}
		enemy_rank = rank;

		const nlohmann::json& tiles = j.at("tiles");
		if (tiles.is_array() == false ||
			(int)tiles.size() != height) {
			return false;
		}
		for (int y = 0; y < height; y++) {
			if (tiles[y].is_array() == false ||
				(int)tiles[y].size() != width) {
				return false;
			}
			for (int x = 0; x < width; x++) {
				Tile& tile = tilemap[y][x];
				if (tile.from_json(tiles[y][x]) == false) {
					return false;
				}
				for (int i = 0; i < tile.get_statuses_count(); i++) {
					if (tile.get_status_id(i) >= get_status_count()) {
						return false;
					}
				}
			}
		}
		if (j.at("factories").is_array() == false ||
			j.at("robots").is_array() == false) {
			return false;
		}
		for (const nlohmann::json& fj : j.at("factories")) {
			Factory* factory = new Factory();

			if (factory->from_json(fj) == false ||
				restore_factory(factory) == false) {
				delete factory;
				return false;
			}
		}
		for (const nlohmann::json& rj : j.at("robots")) {
			Robot* robot = new Robot();

			if (robot->from_json(rj) == false ||
				restore_robot(robot) == false) {
				delete robot;
				return false;
			}
		}

	} catch (...) {
		return false;
	}
	return true;
}