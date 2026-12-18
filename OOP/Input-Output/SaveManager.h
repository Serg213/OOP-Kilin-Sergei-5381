#ifndef SAVE_MANAGER_H
#define SAVE_MANAGER_H

#include <string>
#include <nlohmann/json.hpp>
#include "Game.h"

class SaveManager {
public:
	int get_mode(const std::string& path, std::string& error);

	nlohmann::json save_ability(Abilities* ability);
	Abilities* load_ability(const nlohmann::json& j);

	nlohmann::json save_status(Status* status);
	Status* load_status(const nlohmann::json& j);

	template <class GameType>
	bool save_game(const std::string& path, GameType& game, std::string& error) {
		nlohmann::json j;

		j["mode"] = game.mode;
		j["current_level"] = game.current_level;
		j["width"] = game.width;
		j["height"] = game.height;
		j["player"] = game.player->to_json();
		j["tilemap"] = game.tilemap->to_json();
		j["remaining_speed"] = game.manager->get_remaining_speed();

		return save_to_file(path, j, error);
	}

	template <class GeneratorType>
	bool load_game(const std::string& path, Game<GeneratorType>& game, std::string& error) {
		nlohmann::json j;

		if (load_from_file(path, j, error) == false) {
			return false;
		}
		Tilemap* tilemap = nullptr;
		Robot* player = nullptr;
		GameManager* manager = nullptr;

		int level, width, height, speed;
		bool valid = false;
		try {
			level = j.at("current_level");
			width = j.at("width");
			height = j.at("height");
			speed = j.at("remaining_speed");

			if (j.at("mode") != game.mode ||
				level < 1 ||
				game.generator.has_next_level(level - 1) == false ||
				width < 7 || width > 30 ||
				height < 7 || height > 30 ||
				speed < 0) {

				error = "Invalid save data";
				return false;
			}
			tilemap = new Tilemap(width, height);
			player = new Robot();

			if (tilemap->from_json(j.at("tilemap")) &&
				player->from_json(j.at("player")) &&
				player->get_is_enemy() == false &&
				player->get_is_dead() == false &&
				tilemap->restore_player(player)) {

				manager = new GameManager(tilemap, player);
				manager->set_remaining_speed(speed);
				valid = true;
			}
		} catch (...) {
			valid = false;
		}
		if (valid == false) {
			delete manager;
			delete player;
			delete tilemap;

			error = "Invalid save data";
			return false;
		}
		delete game.manager;
		delete game.player;
		delete game.tilemap;

		game.manager = manager;
		game.player = player;
		game.tilemap = tilemap;
		game.current_level = level;
		game.width = width;
		game.height = height;

		game.game_over = false;
		game.game_won = false;
		game.is_choosing_start_ability = player->get_abilities_count() == 0;
		game.is_choosing_target = false;

		return true;
	}

private:
	bool save_to_file(const std::string& path, const nlohmann::json& j, std::string& error);
	bool load_from_file(const std::string& path, nlohmann::json& j, std::string& error);
};
#endif