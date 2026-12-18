#ifndef ROBOT_H
#define ROBOT_H

#include <vector>
#include "Abilities.h"
#include "Status.h"
#include <nlohmann/json.hpp>

class Robot {
private:
    friend class Tilemap;
    bool is_enemy;
    int max_hp;
    int max_energy;
    int attack;
    int exp_to_up;
    int speed;
    int visible_tiles;
    bool is_dead;

    int x;
    int y;
    int hp;
    int energy;
    int exp;

    std::vector<Abilities*> abilities;
    std::vector<Status*> statuses;
    int waiting_level_up;
    int rank;

public:
    Robot(bool is_enemy = false, int max_hp = 100, int max_energy = 50, int attack = 25, 
        int exp_to_up = 100, int speed = 3, int visible_tiles = 3, bool is_dead = false);
    
    ~Robot();

    int get_hp();
    int get_attack();
    int get_energy();
    int get_max_hp();
    int get_max_energy();
    bool get_is_enemy();
    int get_speed();
    int get_exp();
    int get_exp_to_up();
    int get_visible_tiles();
    bool get_is_dead();
    int get_x();
    int get_y();

    void take_damage(int damage);
    void take_exp(int exp);
    void interaction_with_robots(Robot& other);
    void heal(int heal);
    void regen_energy(int regen);
    bool spend_energy(int amount);
    void get_new_ability(Abilities* ability);
    bool use_ability(int index, Tilemap& map, int target_x, int target_y);
    int get_abilities_count();
    int get_statuses_count();
    
    std::string get_status_name(int index);
    Abilities* get_ability(int index);
    int get_waiting_level_up();
    void use_waiting_level_up();
    bool has_ability(const std::string& name);
    void add_status(Status* status);
    void process_turn_end();
    bool can_use_any_ability();
    int get_rank();
    void reset_for_next_level();
    void raise_rank();

    nlohmann::json to_json();
    bool from_json(const nlohmann::json& j);

private:
    void set_hp(int hp);
    void set_energy(int energy);
    int do_damage();
    void set_position(int x, int y);
    void remove_expired_statuses();
    bool is_valid();
};         
#endif