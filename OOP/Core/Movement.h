#ifndef MOVEMENT_H
#define MOVEMENT_H

class Tilemap;
class Robot;

class Movement {
public:
    bool move_player(Tilemap& map, Robot* player, int dx, int dy, int& remaining_speed);
    bool move_robot_towards(Tilemap& map, Robot* robot, int target_x, int target_y, int& remaining_speed);

private:
    bool try_step(Tilemap& map, Robot* robot, int dx, int dy, int& remaining_speed);
};
#endif