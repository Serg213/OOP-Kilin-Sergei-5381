#include "ConsoleInputSystem.h"
#include <iostream>
#include <fstream>

std::string ConsoleInputSystem::read_command() {
	std::string key;

	if (!(std::cin >> key)) {
		return "quit";
	}
	if (keys.count(key) != 0) {
		return keys.at(key);
	}
	return "";
}

bool ConsoleInputSystem::read_coordinates(int& x, int& y) {
	if (!(std::cin >> x >> y)) {
		std::cin.clear();
		std::cin.ignore(10000, '\n');
		return false;
	}
	return true;
}

std::string ConsoleInputSystem::read_path() {
	std::string path;
	std::cin >> path;
	return path;
}

std::string ConsoleInputSystem::load_from_file(const std::string& path) {
	keys = default_keys;
	std::ifstream file(path);
	if (!file) {
		return "Control config not found, using defaults";
	}
	std::map<std::string, std::string> new_keys;
	std::string line;

	while (std::getline(file, line)) {
		if (line.empty() || line[0] == '#') {
			continue;
		}
		size_t pos = line.find('=');
		if (pos == std::string::npos) {
			return "Invalid config, using defaults";
		}
		std::string command = line.substr(0, pos);
		std::string key = line.substr(pos + 1);

		if (key.empty() || new_keys.count(key) != 0) {
			return "Invalid key, using defaults";
		}
		new_keys[key] = command;
	}
	if (new_keys.size() != default_keys.size()) {
		return "Invalid config, using defaults";
	}
	for (const auto& default_pair : default_keys) {
		int count = 0;

		for (const auto& pair : new_keys) {
			if (pair.second == default_pair.second) {
				count++;
			}
		}
		if (count != 1) {
			return "Invalid commands, using defaults";
		}
	}
	keys = new_keys;
	return "";
}

std::vector<std::string> ConsoleInputSystem::get_help_lines() const {
	std::vector<std::string> lines;
	std::vector<std::string> commands = {
		"move_up",
		"move_left",
		"move_down",
		"move_right",
		"confirm",
		"use_ability",
		"switch_view",
		"show_status",
		"help",
		"save",
		"load",
		"menu",
		"quit",
		"choose_1",
		"choose_2",
		"choose_3",
		"choose_4"
	};
	for (const auto& command : commands) {
		for (const auto& pair : keys) {
			if (pair.second == command) {
				lines.push_back(pair.first + " - " + pair.second);
				break;
			}
		}
	}
	return lines;
}