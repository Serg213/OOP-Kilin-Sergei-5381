#ifndef STATUS_H
#define STATUS_H

#include <string>

class Robot;

class Status {
public:
    virtual ~Status() = default;

    virtual std::string get_name() = 0;
    virtual void on_turn_end(Robot* robot) = 0;
    virtual void stack(Status& other) = 0;
    virtual int absorb_damage(int damage) = 0;
    virtual int modify_speed(int speed) = 0;
    virtual bool blocks_ability() = 0;
    virtual bool is_expired() = 0;
    virtual int get_type_id() = 0;
};
#endif