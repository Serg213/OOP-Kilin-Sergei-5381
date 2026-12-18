#ifndef RANDOM_LEVEL_GENERATOR_H
#define RANDOM_LEVEL_GENERATOR_H

#include <random>
#include "Tilemap.h"

class RandomLevelGenerator {
private:
	std::mt19937 rng;
	int level_count;
	bool endless;

public:
	RandomLevelGenerator(int level_count, bool endless = false);

	bool generate(int level, Tilemap& map);
	bool has_next_level(int level);
};
#endif