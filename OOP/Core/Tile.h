#ifndef TILE_H
#define TILE_H

#include <vector>
#include <nlohmann/json.hpp>

class Robot;
class Factory;

class Tile {
private:
    friend class Tilemap;
    bool is_empty;
    bool is_discovered;
    int passability;

    Robot* robot_on_tile;
    Factory* factory_on_tile;
    std::vector<int> statuses;

public:
    Tile(bool is_empty = true, bool is_discovered = false, int passability = 0);

    bool get_is_empty();
    bool get_is_discovered();
    int get_passability();
    Robot* get_robot_on_tile();
    Factory* get_factory_on_tile();
    
    int get_statuses_count();
    int get_status_id(int index);
    void set_is_discovered(bool is_discovered);
    void set_robot_on_tile(Robot* robot);

    nlohmann::json to_json() const;
    bool from_json(const nlohmann::json& j);

private:
    void set_is_empty(bool is_empty);
    void set_passability(int passability);
    void set_factory_on_tile(Factory* factory);
    void set_obstacle();
    void add_status_id(int id);
    void remove_status_id(int index);
};
#endif