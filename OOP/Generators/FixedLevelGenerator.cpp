#include "FixedLevelGenerator.h"
#include <fstream>
#include <string>

FixedLevelGenerator::FixedLevelGenerator(const std::string& base_path)
	: base_path(base_path) {}

bool FixedLevelGenerator::has_next_level(int level) {
	return level < 3;
}

bool FixedLevelGenerator::generate(int level, Tilemap& map) {
	if (level < 1 || has_next_level(level - 1) == false) {
		return false;
	}
	std::string path = base_path + std::to_string(level) + ".txt";
	std::ifstream in(path);

	if (in.is_open() == false) {
		return false;
	}
	int width = 0;
	int height = 0;

	if (!(in >> width >> height)) {
		return false;
	}
	if (width != map.get_width() || height != map.get_height()) {
		return false;
	}
	for (int y = 0; y < height; y++) {
		std::string row;

		if (!(in >> row)) {
			return false;
		}
		if ((int)row.size() != width) {
			return false;
		}
		for (int x = 0; x < width; x++) {
			char ch = row[x];

			if (ch == '#') {
				map.set_tile_obstacle(x, y);
			} else if (ch == '1') {
				map.set_tile_passability(x, y, 1);
			} else if (ch == '2') {
				map.set_tile_passability(x, y, 2);
			}
		}
	}
	int factory_count = 0;
	if (!(in >> factory_count)) {
		return false;
	}
	for (int i = 0; i < factory_count; i++) {
		int fx = 0;
		int fy = 0;
		int cd = 0;

		if (!(in >> fx >> fy >> cd)) {
			return false;
		}
		if (map.spawn_factory_at(fx, fy, cd) == false) {
			return false;
		}
	}
	int robot_count = 0;
	if (!(in >> robot_count)) {
		return false;
	}

	for (int i = 0; i < robot_count; i++) {
		int type = 0;
		int x = 0;
		int y = 0;

		if (!(in >> type >> x >> y)) {
			return false;
		}
		if (map.is_in_bounds(x, y) == false) {
			return false;
		}
		map.spawn_robot_at(x, y, type != 1);
	}

	int status_tiles = 0;
	if (in >> status_tiles) {
		for (int i = 0; i < status_tiles; i++) {
			int x = 0;
			int y = 0;
			int id = 0;

			if (!(in >> x >> y >> id)) {
				return false;
			}
			if (map.is_in_bounds(x, y) == false ||
				id < 0 || id >= map.get_status_count()) {
				return false;
			}
			map.set_tile_statuses(x, y, id, -1);
		}
	}
	return true;
}