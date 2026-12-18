#include "RandomLevelGenerator.h"
#include <cstdlib>

RandomLevelGenerator::RandomLevelGenerator(int level_count, bool endless)
	: rng(std::random_device{}()), level_count(level_count), endless(endless) {}

bool RandomLevelGenerator::has_next_level(int level) {
	return endless || level < level_count;
}

bool RandomLevelGenerator::generate(int level, Tilemap& map) {
	if (level < 1 || has_next_level(level - 1) == false) {
		return false;
	}
	int width = map.get_width();
	int height = map.get_height();
	int center_x = width / 2;
	int center_y = height / 2;

	map.set_enemy_rank(level);
	map.spawn_factory_at(width - 2, 0, 3);
	std::uniform_int_distribution<int> dice(1, 50);
	std::uniform_int_distribution<int> chance(1, 100);

	int extra_chance = 10 + level * 4;
	if (extra_chance > 50) {
		extra_chance = 50;
	}
	int enemies_spawned = 0;

	for (int y = 1; y < height - 1; y++) {
		for (int x = 1; x < width - 1; x++) {
			if (map.get_tile(x, y).get_is_empty() == false) {
				continue;
			}
			if (std::abs(x - center_x) <= 1 &&
				std::abs(y - center_y) <= 1) {
				continue;
			}
			int value = dice(rng);
			if (value <= 7) {
				if (chance(rng) <= extra_chance) {
					map.spawn_robot_at(x, y, true);
					enemies_spawned++;
				}
			} else if (value <= 10) {
				if (chance(rng) <= extra_chance) {
					map.spawn_robot_at(x, y, false);
				}
			} else if (value <= 16) {
				if (chance(rng) <= extra_chance) {
					map.set_tile_passability(x, y, 1);
				}
			} else if (value <= 20) {
				if (chance(rng) <= extra_chance) {
					map.set_tile_passability(x, y, 2);
				}
			} else if (value <= 32) {
				if (chance(rng) <= extra_chance) {
					map.set_tile_obstacle(x, y);
				}
			}
			if (map.get_tile(x, y).get_is_empty()) {
				if (chance(rng) <= extra_chance) {
					int s1 = std::uniform_int_distribution<int>(0, 3)(rng);
					int s2 = -1;

					if (chance(rng) <= extra_chance / 3) {
						s2 = std::uniform_int_distribution<int>(0, 3)(rng);
					}
					map.set_tile_statuses(x, y, s1, s2);
				}
			}
		}
	}
	if (enemies_spawned == 0) {
		for (int y = height - 2; y >= 1; y--) {
			for (int x = width - 2; x >= 1; x--) {
				if (map.get_tile(x, y).get_is_empty() == false || (x == center_x && y == center_y)) {
					continue;
				}
				map.spawn_robot_at(x, y, true);
				enemies_spawned++;
				break;
			}
			if (enemies_spawned > 0) {
				break;
			}
		}
	}
	return true;
}