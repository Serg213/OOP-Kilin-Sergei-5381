#ifndef FACTORY_H
#define FACTORY_H

#include <nlohmann/json.hpp>
class Tilemap;

class Factory {
private:
    int spawn_cd;
    int cd_to_next_spawn;
    int x;
    int y;

public:
    Factory(int spawn_cd = 3, int x = 0, int y = 0);
    
    void iteration(Tilemap& map);
    int get_x();
    int get_y();

    nlohmann::json to_json() const;
    bool from_json(const nlohmann::json& j);

private:
    void spawn_enemy(Tilemap& map);
};
#endif