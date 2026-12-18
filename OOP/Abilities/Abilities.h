#ifndef ABILITIES_H
#define ABILITIES_H

#include <string>

class Robot;
class Tilemap;

class Abilities {
public:
    virtual ~Abilities() = default;

    virtual bool use_ability(Robot* robot, Tilemap& map, int target_x, int target_y) = 0;
    virtual std::string get_name() = 0;
    virtual bool needs_target() = 0;
    virtual void upgrade() = 0;
    virtual int get_cost() = 0;
    virtual int get_type_id() = 0;
};
#endif