#ifndef APP_H
#define APP_H

#include <string>
#include "ConsoleInputSystem.h"
#include "Visualizer.h"
#include "SaveManager.h"

class App {
private:
	ConsoleInputSystem input;
	Visualizer<true> visualizer;
	SaveManager saveManager;
	bool running = true;

public:
	void run();

private:
	void start_game(int mode, const std::string& path);
	template <class GameType>
	void play_game(GameType& game, const std::string& path);
};
#endif