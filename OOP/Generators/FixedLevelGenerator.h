#ifndef FIXED_LEVEL_GENERATOR_H
#define FIXED_LEVEL_GENERATOR_H

#include <string>
#include "Tilemap.h"

class FixedLevelGenerator {
private:
	std::string base_path;

public:
	FixedLevelGenerator(const std::string& base_path);

	bool generate(int level, Tilemap& map);
	bool has_next_level(int level);
};
#endif