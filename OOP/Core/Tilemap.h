#ifndef TILEMAP_H
#define TILEMAP_H

#include "Tile.h"
#include "Movement.h"
#include <vector>
#include <random>
#include <nlohmann/json.hpp>

class Robot;
class Factory;
class Status;

class Tilemap {
private:
    int width;
    int height;
    std::vector<std::vector<Tile>> tilemap;
    std::vector<Robot*> robots;
    std::vector<Factory*> factories;
    Movement movement;
    std::mt19937 rng{std::random_device{}()};
    int enemy_rank = 1;

public:
    Tilemap(int width = 15, int height = 15);
    ~Tilemap();

    bool is_in_bounds(int x, int y);
    int get_width();
    int get_height();
    Tile& get_tile(int x, int y);
    std::vector<Factory*>& get_factories();
    std::vector<Robot*>& get_robots();

    bool spawn_player(Robot* player);
    void spawn_enemy_near(int x, int y);
    bool move_robot(Robot* robot, int new_x, int new_y);
    void remove_robot(Robot* robot);
    bool move_player_step(Robot* player, int dx, int dy, int& remaining_speed);
    bool move_robot_towards(Robot* robot, int target_x, int target_y, int& remaining_speed);
    void update_discovered(Robot* player);

    void set_tile_obstacle(int x, int y);
    void set_tile_passability(int x, int y, int value);
    void set_tile_statuses(int x, int y, int status1, int status2);
    void spawn_robot_at(int x, int y, bool is_enemy);
    bool spawn_factory_at(int x, int y, int cd);
    void set_enemy_rank(int rank);
    int get_status_count();
    bool restore_player(Robot* player);

    nlohmann::json to_json();
    bool from_json(const nlohmann::json& j);

private:
    void set_width(int width);
    void set_height(int height);
    void check_bounds();
    void place_robot(Robot* robot, int x, int y);

    Robot* create_robot(bool is_enemy);
    Status* create_status(int id);
    void apply_tile_statuses(Robot* robot, int x, int y);
    bool put_on_tile(Robot* robot);
    bool restore_robot(Robot* robot);
    bool restore_factory(Factory* factory);
};
#endif