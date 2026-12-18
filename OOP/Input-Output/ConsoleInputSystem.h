#ifndef CONSOLE_INPUT_SYSTEM_H
#define CONSOLE_INPUT_SYSTEM_H

#include <map>
#include <string>
#include <vector>

class ConsoleInputSystem {
private:
	const std::map<std::string, std::string> default_keys = {
		{"w", "move_up"},
		{"s", "move_down"},
		{"a", "move_left"},
		{"d", "move_right"},
		{"end", "confirm"},
		{"e", "use_ability"},
		{"v", "switch_view"},
		{"status", "show_status"},
		{"help", "help"},
		{"save", "save"},
		{"load", "load"},
		{"menu", "menu"},
		{"quit", "quit"},
		{"1", "choose_1"},
		{"2", "choose_2"},
		{"3", "choose_3"},
		{"4", "choose_4"}
	};
	std::map<std::string, std::string> keys = default_keys;

public:
	std::string read_command();
	bool read_coordinates(int& x, int& y);
	std::string read_path();

	std::string load_from_file(const std::string& path);
	std::vector<std::string> get_help_lines() const;
};
#endif